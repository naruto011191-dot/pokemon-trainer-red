from pathlib import Path
from datetime import datetime
import hashlib
import os
import re
import shutil
import subprocess

root = Path.cwd().resolve()
source = root / 'src/save.c'
header = root / 'include/pokemon_storage_system.h'
base = Path.home() / 'pokeemerald-magicbox-backups' / 'MAGIC_BOX_V1_20261028_231916_706564'
if not (base / 'manifest.json').is_file() or not source.is_file() or not header.is_file():
    raise SystemExit('Snapshot V1 o sorgenti non trovati. Nessuna modifica.')
original = {p: p.read_bytes() for p in (source, header)}
text = original[source].decode('utf-8')
head = original[header].decode('utf-8')
if text.count('MAGIC_BOX_V2_SATELLITE_LAYOUT') != 1 or text.count('MAGIC_BOX_V2_SATELLITE_IO') != 1:
    raise SystemExit('Mancano le Fasi 1/2A o sono duplicate.')
if 'MAGIC_BOX_V2_ACTIVE' in text:
    raise SystemExit('La Fase 2B risulta gia presente.')


def replace_one(hay, old, new, tag):
    if hay.count(old) != 1:
        raise ValueError(f'{tag}: attesa una occorrenza, trovate {hay.count(old)}')
    return hay.replace(old, new, 1)


def edit_function(name, transform):
    global text
    pattern = re.compile(r'(?m)^\s*(?:static\s+)?(?:void|u8|u16|u32|s8|s16|s32|bool8|bool32)\s+' + re.escape(name) + r'\s*\([^;]*\)\s*\{')
    found = list(pattern.finditer(text))
    if len(found) != 1:
        raise ValueError(f'{name}: definizione non univoca ({len(found)})')
    match = found[0]
    depth = 0
    end = None
    for i in range(match.end()-1, len(text)):
        if text[i] == '{':
            depth += 1
        elif text[i] == '}':
            depth -= 1
            if depth == 0:
                end = i + 1
                break
    if end is None:
        raise ValueError(f'{name}: corpo incompleto')
    before = text[match.start():end]
    after = transform(before)
    if before == after:
        raise ValueError(f'{name}: modifica vuota')
    text = text[:match.start()] + after + text[end:]


# Indipendenza dall'attuale TOTAL_BOXES_COUNT per la capacita obiettivo.
old_projected = '''#define MBV2_PROJECTED_PACKED_SIZE \\
    (PKMN_STORAGE_PACKED_SIZE \\
     + (MBV2_TARGET_BOX_COUNT - TOTAL_BOXES_COUNT) \\
     * MBV2_PACKED_BYTES_PER_BOX)'''
new_projected = '''#define MBV2_PROJECTED_PACKED_SIZE \\
    (1 + MBV2_TARGET_BOX_COUNT * IN_BOX_COUNT * PACKED_BOX_MON_SIZE \\
     + MBV2_TARGET_BOX_COUNT * (BOX_NAME_LENGTH + 1) \\
     + MBV2_TARGET_BOX_COUNT + PKMN_STORAGE_PACKED_FUSIONS_SIZE)'''
text = replace_one(text, old_projected, new_projected, 'capacita V2')
text = replace_one(text, 'STATIC_ASSERT(PKMN_STORAGE_PACKED_SIZE == 46171, PokemonStoragePackedSizeChanged);',
                   'STATIC_ASSERT(PKMN_STORAGE_PACKED_SIZE == 50151, PokemonStoragePackedSizeChanged);', 'dimensione stream')
text = replace_one(text, 'STATIC_ASSERT(PKMN_STORAGE_PACKED_SIZE <= PKMN_STORAGE_TOTAL_CAPACITY, PokemonStoragePackedFreeSpace);',
                   'STATIC_ASSERT(PKMN_STORAGE_PACKED_SIZE <= 50264, PokemonStoragePackedFreeSpace);', 'limite flash')

new_code = r'''
// MAGIC_BOX_V2_ACTIVE
// A save slot is V2 only if its last SB1 sector has a valid
// full-sector checksum AND the V2 marker. Old slots use V1 checksums.
static bool8 sMagicBoxV2Loaded;

static bool8 MagicBoxV2IsSlot(u16 firstSector)
{
    u16 i;
    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)
    {
        ReadFlashSector(firstSector + i, gReadWriteSector);
        if (gReadWriteSector->id == SECTOR_ID_SAVEBLOCK1_END
         && gReadWriteSector->signature == SECTOR_SIGNATURE
         && MagicBoxV2SectorHasMarker(gReadWriteSector->data)
         && CalculateChecksum(gReadWriteSector->data, SECTOR_DATA_SIZE)
              == gReadWriteSector->checksum)
            return TRUE;
    }
    return FALSE;
}

// V1 metadata follows 690 packed mons. Move it from high to low
// so expanding to 750 mons never destroys the source metadata.
#define MBV1_NAMES_OFFSET (1 + 23 * IN_BOX_COUNT * PACKED_BOX_MON_SIZE)
#define MBV1_WALLPAPERS_OFFSET (MBV1_NAMES_OFFSET + 23 * (BOX_NAME_LENGTH + 1))
#define MBV1_FUSIONS_OFFSET (MBV1_WALLPAPERS_OFFSET + 23)
STATIC_ASSERT(MBV1_FUSIONS_OFFSET + PKMN_STORAGE_PACKED_FUSIONS_SIZE == 46171,
              MagicBoxV2_V1PackedLayoutChanged);

static const u8 sMagicBoxV2NewBoxNames[2][BOX_NAME_LENGTH + 1] =
{
    _("BOX 24"),
    _("BOX 25")
};

static void MagicBoxV2MigrateV1PackedData(void)
{
    u8 *data = (u8 *)gPokemonStoragePtr;

    memmove(data + PKMN_STORAGE_PACKED_FUSIONS_OFFSET,
            data + MBV1_FUSIONS_OFFSET,
            PKMN_STORAGE_PACKED_FUSIONS_SIZE);
    memmove(data + PKMN_STORAGE_PACKED_WALLPAPERS_OFFSET,
            data + MBV1_WALLPAPERS_OFFSET, 23);
    memmove(data + PKMN_STORAGE_PACKED_NAMES_OFFSET,
            data + MBV1_NAMES_OFFSET, 23 * (BOX_NAME_LENGTH + 1));

    memcpy(data + PKMN_STORAGE_PACKED_NAMES_OFFSET + 23 * (BOX_NAME_LENGTH + 1),
           sMagicBoxV2NewBoxNames, sizeof(sMagicBoxV2NewBoxNames));
    memset(data + PKMN_STORAGE_PACKED_WALLPAPERS_OFFSET + 23, 0, 2);
    memset(data + MBV1_NAMES_OFFSET, 0,
           (MBV2_TARGET_BOX_COUNT - 23) * IN_BOX_COUNT * PACKED_BOX_MON_SIZE);
}
'''
text = replace_one(text, '// End Magic Box V2 satellite I/O.',
                   new_code + '\n// End Magic Box V2 satellite I/O.', 'helper lettura/versione')


def edit_prepare(body):
    body = replace_one(body, 'u32 storageOffset = PKMN_STORAGE_SB2_SOURCE_OFFSET;',
                       'u32 storageOffset = MBV2_SB2_STREAM_START;', 'offset scrittura SB2')
    old = '''        for (i = 0; i < size; i++)
            gReadWriteSector->data[i] = data[i];'''
    new = old + '''

        if (sectorId >= SECTOR_ID_SAVEBLOCK1_START
         && sectorId <= SECTOR_ID_SAVEBLOCK1_END)
            MagicBoxV2WriteSaveBlock1Satellite(sectorId, gReadWriteSector->data);'''
    return replace_one(body, old, new, 'preparazione SB1')
edit_function('PrepareSaveSectorData', edit_prepare)


def edit_checksum(body):
    pattern = re.compile(r'\|\| \(sectorId >= SECTOR_ID_PKMN_STORAGE_START\s*&& sectorId <= SECTOR_ID_PKMN_STORAGE_END\)\)')
    if len(pattern.findall(body)) != 1:
        raise ValueError('checksum scrittura V2: condizione inattesa')
    replacement = ("|| (sectorId >= SECTOR_ID_PKMN_STORAGE_START\n"
                   "      && sectorId <= SECTOR_ID_PKMN_STORAGE_END)\n"
                   "     || (sectorId >= SECTOR_ID_SAVEBLOCK1_START\n"
                   "      && sectorId <= SECTOR_ID_SAVEBLOCK1_END))")
    body = pattern.sub(replacement, body)
    # Never index locations[] with a special sector ID (>= 14).
    needle = '    return CalculateChecksum(locations[sectorId].data, locations[sectorId].size);'
    safe = ('    if (sectorId >= NUM_SECTORS_PER_SLOT)\n'
            '        return CalculateChecksum(gReadWriteSector->data, SECTOR_DATA_SIZE);\n\n'
            + needle)
    return replace_one(body, needle, safe, 'guardia indici scrittura')
edit_function('CalculateSaveSectorChecksum', edit_checksum)


def edit_valid(body):
    body = replace_one(body, '    // Check save slot 1',
        '''    bool8 slot1V2 = MagicBoxV2IsSlot(0);
    bool8 slot2V2 = MagicBoxV2IsSlot(NUM_SECTORS_PER_SLOT);

    // Check save slot 1''', 'rilevamento due slot')
    pattern = re.compile(r'gReadWriteSector->id == SECTOR_ID_SAVEBLOCK2\s*\?\s*SECTOR_DATA_SIZE\s*:\s*locations\[gReadWriteSector->id\]\.size')
    if len(pattern.findall(body)) != 2:
        raise ValueError('checksum GetSaveValidStatus: occorrenze inattese')
    slotvars = iter(('slot1V2', 'slot2V2'))
    def checksum_expr(_):
        slotvar = next(slotvars)
        return f'''(gReadWriteSector->id == SECTOR_ID_SAVEBLOCK2
                  || ({slotvar}
                   && gReadWriteSector->id >= SECTOR_ID_SAVEBLOCK1_START
                   && gReadWriteSector->id <= SECTOR_ID_SAVEBLOCK1_END))
                    ? SECTOR_DATA_SIZE
                    : locations[gReadWriteSector->id].size'''
    body = pattern.sub(checksum_expr, body)
    # Reject an invalid footer ID before accessing locations[id].
    old = 'if (gReadWriteSector->signature == SECTOR_SIGNATURE)'
    if body.count(old) != 2:
        raise ValueError('verifica ID settori: attese 2 condizioni di firma')
    body = body.replace(old,
        'if (gReadWriteSector->signature == SECTOR_SIGNATURE\n'
        '         && gReadWriteSector->id < NUM_SECTORS_PER_SLOT)')
    return body
edit_function('GetSaveValidStatus', edit_valid)


def edit_copy(body):
    # An invalid footer ID must not be used as a locations[] index.
    body = replace_one(body, '        id = gReadWriteSector->id;',
        '        id = gReadWriteSector->id;\n'
        '        if (id >= NUM_SECTORS_PER_SLOT)\n'
        '            continue;', 'guardia indici caricamento')
    body = replace_one(body, '    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)',
        '''    sMagicBoxV2Loaded = MagicBoxV2IsSlot(slotOffset);

    for (i = 0; i < NUM_SECTORS_PER_SLOT; i++)''', 'versione slot selezionato')
    body = replace_one(body,
        'id == SECTOR_ID_SAVEBLOCK2 ? SECTOR_DATA_SIZE : locations[id].size',
        '''(id == SECTOR_ID_SAVEBLOCK2
              || (sMagicBoxV2Loaded
               && id >= SECTOR_ID_SAVEBLOCK1_START
               && id <= SECTOR_ID_SAVEBLOCK1_END))
                ? SECTOR_DATA_SIZE : locations[id].size''', 'checksum lettura')
    body = replace_one(body, 'u32 storageOffset = PKMN_STORAGE_SB2_SOURCE_OFFSET;',
        '''u32 storageOffset = sMagicBoxV2Loaded
                    ? MBV2_SB2_STREAM_START : PKMN_STORAGE_SB2_SOURCE_OFFSET;
                u32 packedSize = sMagicBoxV2Loaded ? PKMN_STORAGE_PACKED_SIZE : 46171;''',
        'offset SB2 due versioni')
    body = replace_one(body, 'if (PKMN_STORAGE_PACKED_SIZE > storageOffset)\n                    remaining = PKMN_STORAGE_PACKED_SIZE - storageOffset;',
        'if (packedSize > storageOffset)\n                    remaining = packedSize - storageOffset;', 'lunghezza vecchio stream')
    old = '''                for (j = 0; j < locations[id].size; j++)
                    ((u8 *)locations[id].data)[j] = gReadWriteSector->data[j];'''
    new = old + '''

                if (sMagicBoxV2Loaded
                 && id >= SECTOR_ID_SAVEBLOCK1_START
                 && id <= SECTOR_ID_SAVEBLOCK1_END)
                    MagicBoxV2ReadSaveBlock1Satellite(id, gReadWriteSector->data, locations);'''
    return replace_one(body, old, new, 'staging satellite SB1')
edit_function('CopySaveSlotData', edit_copy)


def edit_saving(body):
    begin = body.find('    case SAVE_LINK:')
    end = body.find('    case SAVE_OVERWRITE_DIFFERENT_FILE:', begin)
    if begin < 0 or end < 0 or 'HandleReplaceSector' not in body[begin:end]:
        raise ValueError('ramo SAVE_LINK inatteso')
    return (body[:begin] + '''    case SAVE_LINK:
    case SAVE_EREADER:
        // V2 satellites live in SB1: partial SB1-only saves are unsafe.
        CopyPartyAndObjectsToSave();
        WriteSaveSectorOrSlot(FULL_SAVE_SLOT, gRamSaveSectorLocations);
        SavePokemonStorageExtension();
        break;
''' + body[end:])
edit_function('HandleSavingData', edit_saving)

load_old = '''            if (LoadPokemonStorageExtension() != SAVE_STATUS_OK)
                status = SAVE_STATUS_ERROR;
            else
                UnpackPokemonStorageInPlace();'''
load_new = '''            if (LoadPokemonStorageExtension() != SAVE_STATUS_OK)
                status = SAVE_STATUS_ERROR;
            else
            {
                if (!sMagicBoxV2Loaded)
                    MagicBoxV2MigrateV1PackedData();
                UnpackPokemonStorageInPlace();
            }'''
text = replace_one(text, load_old, load_new, 'migrazione al caricamento')
head = replace_one(head, '#define TOTAL_BOXES_COUNT       23',
                   '#define TOTAL_BOXES_COUNT       25', '25 box')

# Pure-Python proof of the V1->V2 metadata shuffle.
old_len, new_len = 46171, 50151
old_names = 1 + 23 * 30 * 66
old_walls = old_names + 23 * 9
old_fusions = old_walls + 23
new_names = 1 + 25 * 30 * 66
new_walls = new_names + 25 * 9
new_fusions = new_walls + 25
assert old_fusions + 400 == old_len and new_fusions + 400 == new_len
sim = bytearray(new_len)
sim[old_names:old_walls] = bytes([0x31])*207
sim[old_walls:old_fusions] = bytes([0x32])*23
sim[old_fusions:old_len] = bytes([0x33])*400
sim[new_fusions:new_fusions+400] = sim[old_fusions:old_len]
sim[new_walls:new_walls+23] = sim[old_walls:old_fusions]
sim[new_names:new_names+207] = sim[old_names:old_walls]
sim[old_names:new_names] = bytes(new_names-old_names)
assert sim[new_names:new_names+207] == bytes([0x31])*207
assert sim[new_walls:new_walls+23] == bytes([0x32])*23
assert sim[new_fusions:new_fusions+400] == bytes([0x33])*400
print('Simulazione V1 -> V2 (nomi/sfondi/fusioni): OK')

stage = base / 'v2_stages' / ('phase2b_' + datetime.now().strftime('%Y%m%d_%H%M%S_%f'))
stage.mkdir(parents=True, exist_ok=False)
for path in original:
    dst = stage / path.relative_to(root)
    dst.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(path, dst)
    assert dst.read_bytes() == original[path]
print('Backup fase 2B:', stage)

modified = {source: text.encode('utf-8'), header: head.encode('utf-8')}

def restore():
    for p, data in original.items():
        temp = p.with_name('.' + p.name + '.mbv2_rollback.tmp')
        temp.write_bytes(data)
        os.replace(temp, p)
        if p.read_bytes() != data:
            raise RuntimeError('ROLLBACK FALLITO: ' + str(p))

try:
    for p, data in modified.items():
        temp = p.with_name('.' + p.name + '.mbv2_apply.tmp')
        temp.write_bytes(data)
        os.replace(temp, p)
    log_path = stage / 'build.log'
    with log_path.open('w') as log:
        result = subprocess.run(['make', '-j4', 'firered'], cwd=root,
                                stdout=log, stderr=subprocess.STDOUT)
    output = log_path.read_text(errors='replace').splitlines()
    if result.returncode:
        print('\n'.join(output[-75:]))
        raise RuntimeError('Build V2 fallita; ripristino sorgenti.')
except BaseException as exc:
    restore()
    print('SORGENTI RIPRISTINATI. ROM/oggetti build da ricompilare se necessario.')
    raise SystemExit(str(exc))

print('\nFASE 2B: COMPILAZIONE OK')
for line in output:
    if any(k in line for k in ('EWRAM:', 'IWRAM:', 'ROM:')):
        print(line.strip())
print('Box attivi: 25; riconoscimento V1/V2: integrato; lettura e scrittura SB1: attivate.')
print('Backup per rollback:', stage)
print('Ripristino manuale sorgenti:')
for p in original:
    print(f"cp -a '{stage / p.relative_to(root)}' '{p}'")
print('Dopo il ripristino rieseguire: make -j4 firered')
print('TESTARE SOLO CON UNA COPIA DEL SALVATAGGIO.')
