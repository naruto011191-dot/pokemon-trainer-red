from pathlib import Path
import json
import re

source = Path('data/maps/SaffronCity_PokemonTrainerFanClub_Frlg/scripts.inc')
target = Path('data/maps/FrontCity_House2_Frlg/map.json')
scripts = target.with_name('scripts.inc')


def stop(message):
    raise SystemExit('STOP: ' + message + '; nessuna modifica')


old_map = target.read_text()
old_scripts = scripts.read_text()
m = json.loads(old_map)
marker = '@ FRONT_CITY_FAN_DIALOGUES_V1'
if marker in old_scripts:
    stop('dialoghi dedicati gia presenti')

# Read the CURRENT Saffron dialogue, preserving its player-fan wording.
blocks = {
    match.group(1): match.group(2)
    for match in re.finditer(
        r'(?ms)^([A-Za-z_]\w*)::?[ \t]*\n(.*?)(?=^[A-Za-z_]\w*::?[ \t]*\n|\Z)',
        source.read_text()
    )
}
old_prefix = 'SaffronCity_PokemonTrainerFanClub_EventScript_'
fans = []
for obj in m.get('object_events', []):
    label = obj.get('script', '')
    if not label.startswith(old_prefix):
        continue
    body = blocks.get(label)
    if body is None:
        stop('script sorgente mancante: ' + label)
    ids = re.findall(r'setvar\s+VAR_0x8004,\s*FANCLUB_MEMBER([1-8])\b', body)
    if len(ids) != 1:
        stop('NPC non riconosciuto come membro del club: ' + label)
    fans.append((obj, label, int(ids[0])))
if len(fans) != 8 or {i for _, _, i in fans} != set(range(1, 9)):
    stop('non risultano otto membri distinti collegati ai vecchi script')

# Favorites follow the current object order; each fan keeps its membership ID.
favorites = [
    ('BRAWLY', [
        ["I'm a fan of BRAWLY!", 'His fighting spirit is amazing.'],
        ["You'll have to impress me if you", 'want me cheering for you!'],
    ]),
    ('NOLAND', [
        ['NOLAND is my favorite TRAINER!'],
        ['He can make so many different', 'POKEMON shine in battle.'],
    ]),
    ('GRETA', [
        ['I cheer for GRETA!', 'She never gives up in battle.'],
        ["That's the spirit I admire!"],
    ]),
    ('TUCKER', [
        ['TUCKER turns every battle', 'into a spectacular show.'],
        ["That's why I'm his fan!"],
    ]),
    ('LUCY', [
        ['LUCY stays so calm in battle.'],
        ["That's the kind of confidence", 'I wish I had!'],
    ]),
    ('SPENSER', [
        ['I admire SPENSER.'],
        ['The bond he shares with his', 'POKEMON is something special.'],
    ]),
    ('BRANDON', [
        ['BRANDON never backs down from', 'a challenge.'],
        ["That's a TRAINER worth cheering!"],
    ]),
    ('ANABEL', [
        ['ANABEL seems to understand her', 'POKEMON without saying a word.'],
        ['Watching her battle is amazing!'],
    ]),
]


def text(label, paragraphs):
    lines = []
    for pi, paragraph in enumerate(paragraphs):
        for li, line in enumerate(paragraph):
            if '"' in line or '\\' in line:
                stop('carattere inatteso nel nuovo testo')
            expanded = line.replace('{PLAYER}', 'PLAYER7')
            if len(expanded) > 32:
                stop('riga del dialogo troppo lunga: ' + line)
            if li + 1 < len(paragraph):
                ending = r'\n'
            elif pi + 1 < len(paragraphs):
                ending = r'\p'
            else:
                ending = '$'
            lines.append('    .string "' + line + ending + '"')
    return label + '::\n' + '\n'.join(lines) + '\n\n'


def copy_player_text(old_entry, new_label):
    body = blocks.get(old_entry)
    if body is None:
        stop('ramo del dialogo mancante: ' + old_entry)
    refs = re.findall(r'(?m)^\s*msgbox\s+(\w+)\b', body)
    if len(refs) != 1 or refs[0] not in blocks:
        stop('testo del giocatore da verificare: ' + old_entry)
    contents = blocks[refs[0]].strip()
    if not contents or any(
        not line.strip().startswith('.string ') for line in contents.splitlines()
    ):
        stop('blocco di testo diverso dal previsto: ' + refs[0])
    return new_label + '::\n' + contents + '\n\n'


new_blocks = []
report = []
for (obj, old_entry, member), (favorite, paragraphs) in zip(fans, favorites):
    label = 'FrontCity_House2_FanClub_Member' + str(member)
    obj['script'] = label
    new_blocks.append(f'''{label}::
    lock
    faceplayer
    setvar VAR_0x8004, FANCLUB_MEMBER{member}
    specialvar VAR_RESULT, Script_IsFanClubMemberFanOfPlayer
    goto_if_eq VAR_RESULT, TRUE, {label}_PlayerFan
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, (NUM_TRAINER_FAN_CLUB_MEMBERS - 1), {label}_OnlyOtherFan
    msgbox {label}_Text_Favorite, MSGBOX_DEFAULT
    release
    end

{label}_PlayerFan::
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, 1, {label}_OnlyPlayerFan
    msgbox {label}_Text_PlayerFan, MSGBOX_DEFAULT
    release
    end

{label}_OnlyPlayerFan::
    msgbox {label}_Text_OnlyPlayerFan, MSGBOX_DEFAULT
    release
    end

{label}_OnlyOtherFan::
    msgbox {label}_Text_OnlyOtherFan, MSGBOX_DEFAULT
    release
    end

''')
    new_blocks.append(text(label + '_Text_Favorite', paragraphs))
    new_blocks.append(text(label + '_Text_OnlyOtherFan', [
        ['Everyone here cheers for you,', '{PLAYER}.'],
        ["But I'm still " + favorite + "'s fan.", "You'll have to win me over!"],
    ]))
    new_blocks.append(copy_player_text(old_entry + 'PlayersFan', label + '_Text_PlayerFan'))
    new_blocks.append(copy_player_text(old_entry + 'OnlyFan', label + '_Text_OnlyPlayerFan'))
    report.append(f'Member{member}: {favorite} ({old_entry.removeprefix(old_prefix)})')

added = ''.join(new_blocks)
labels = re.findall(r'(?m)^(\w+)::', added)
if len(labels) != len(set(labels)):
    stop('etichette duplicate nei nuovi dialoghi')
existing = set(re.findall(r'(?m)^(\w+)::?', old_scripts))
if existing.intersection(labels):
    stop('una delle nuove etichette esiste gia')
if 'Script_BufferFanClubTrainerName' in added or old_prefix in added:
    stop('riferimento residuo ai vecchi dialoghi')
references = re.findall(r'\bFrontCity_House2_FanClub_Member\w*\b', added)
if not set(references).issubset(set(labels)):
    stop('riferimento a un nuovo dialogo non definito')

new_scripts = old_scripts.rstrip() + '\n\n' + marker + '\n\n' + added
new_map = json.dumps(m, indent=2, ensure_ascii=False) + '\n'
# Recheck before writing, so no concurrent edit is overwritten.
if target.read_text() != old_map or scripts.read_text() != old_scripts:
    stop('i file sono cambiati durante il controllo; chiudi Porymap')
target.write_text(new_map)
scripts.write_text(new_scripts)
print('OK: otto dialoghi dedicati a Front City; stati dei fan conservati')
for line in report:
    print(line)
