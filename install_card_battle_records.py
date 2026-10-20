from pathlib import Path
import re

prepared = {}

def stop(message):
    raise SystemExit('STOP: ' + message + '; nessuna modifica')

def read(path):
    p = Path(path)
    if p not in prepared:
        prepared[p] = p.read_text()
    return prepared[p]

def edit(path, pattern, replacement):
    s = read(path)
    if len(re.findall(pattern, s)) != 1:
        stop('contenuto inatteso in ' + path)
    prepared[Path(path)] = re.sub(pattern, lambda m: replacement, s)

def add_include(path, header):
    line = '#include "' + header + '"'
    if line not in read(path):
        edit(path, r'(?m)^#include "global.h"$',
             '#include "global.h"\n' + line)

stats = 'include/constants/game_stat.h'
s = read(stats)
if re.search(r'(?m)^#define\s+GAME_STAT_\w+\s+(?:55|56)\b', s):
    stop('statistiche 55 o 56 gia assegnate')
if not re.search(r'(?m)^#define\s+NUM_GAME_STATS\s+64\b', s):
    stop('dimensione del blocco statistiche diversa dal previsto')
edit(stats, r'(?m)^#define NUM_USED_GAME_STATS[ \t]+55[^\n]*$',
     '#define GAME_STAT_CHAMP_BATTLE_RECORD  55\n'
     '#define GAME_STAT_GYM_BATTLE_RECORD    56\n'
     '#define NUM_USED_GAME_STATS            57')

common = 'include/constants/flags.h'
frlg = 'include/constants/flags_frlg.h'
read(common)
read(frlg)
old_names = ('FLAG_0x023', 'FLAG_UNUSED_0x023')
tokens = re.compile(r'\b(?:' + '|'.join(old_names) + r')\b')
for root in ('include', 'src', 'data'):
    for p in Path(root).rglob('*'):
        if not p.is_file() or p.suffix not in ('.h', '.c', '.inc', '.s', '.json', '.pory'):
            continue
        for n, line in enumerate(p.read_text(errors='replace').splitlines(), 1):
            if not tokens.search(line):
                continue
            if p in (Path(common), Path(frlg)) and re.match(
                    r'^\s*#define\s+(?:FLAG_0x023|FLAG_UNUSED_0x023)\b', line):
                continue
            stop(f'flag 0x023 usato in {p}:{n}')
for path in (common, frlg):
    for name, value in re.findall(
            r'(?m)^#define\s+(FLAG_\w+)\s+(0x[0-9a-fA-F]+)\b', read(path)):
        if int(value, 16) == 0x23 and name not in old_names:
            stop('flag 0x023 gia assegnato a ' + name)
edit(frlg, r'(?m)^#define\s+FLAG_0x023\s+0x023[^\n]*$',
     '#define FLAG_LOCAL_BATTLE_RECORDS_INITIALIZED  0x023')
edit(common, r'(?m)^#define\s+FLAG_UNUSED_0x023\s+0x23[^\n]*$',
     '// 0x023 reserved for FLAG_LOCAL_BATTLE_RECORDS_INITIALIZED.')

header = 'include/title_defense.h'
if 'TitleDefense_GetBattleRecord' in read(header):
    stop('contatori gia installati')
edit(header, r'(?m)^#endif[^\n]*$',
     'u32 TitleDefense_GetBattleRecord(bool8 frontCity);\n'
     'void TitleDefense_RecordBattleResult(bool8 frontCity, u8 outcome);\n\n'
     '#endif // GUARD_TITLE_DEFENSE_H')

backend = 'src/title_defense.c'
add_include(backend, 'overworld.h')
add_include(backend, 'constants/game_stat.h')
add_include(backend, 'battle.h')
edit(backend,
     r'(?m)^[ \t]*if \(kind != 0\)\s*\n'
     r'[ \t]*TrainerFanClub_RecordLocalBattle\(kind == 2, gBattleOutcome\);',
'''    if (kind != 0)
    {
        TitleDefense_RecordBattleResult(kind == 2, gBattleOutcome);
        TrainerFanClub_RecordLocalBattle(kind == 2, gBattleOutcome);
    }''')
prepared[Path(backend)] += '''
// Independent records: low 16 bits = wins, high 16 bits = losses.
static void InitLocalBattleRecords(void)
{
    if (!FlagGet(FLAG_LOCAL_BATTLE_RECORDS_INITIALIZED))
    {
        // Migrate existing title-defense wins before recording a new result.
        SetGameStat(GAME_STAT_CHAMP_BATTLE_RECORD, VarGet(VAR_TITLE_DEFENSE_WINS));
        SetGameStat(GAME_STAT_GYM_BATTLE_RECORD, 0);
        FlagSet(FLAG_LOCAL_BATTLE_RECORDS_INITIALIZED);
    }
}

u32 TitleDefense_GetBattleRecord(bool8 frontCity)
{
    InitLocalBattleRecords();
    return GetGameStat(frontCity ? GAME_STAT_GYM_BATTLE_RECORD
                                : GAME_STAT_CHAMP_BATTLE_RECORD);
}

void TitleDefense_RecordBattleResult(bool8 frontCity, u8 outcome)
{
    u8 stat;
    u32 data;

    if (outcome != B_OUTCOME_WON && outcome != B_OUTCOME_LOST)
        return;
    InitLocalBattleRecords();
    stat = frontCity ? GAME_STAT_GYM_BATTLE_RECORD : GAME_STAT_CHAMP_BATTLE_RECORD;
    data = GetGameStat(stat);
    if (outcome == B_OUTCOME_WON)
    {
        if ((data & 0xFFFF) != 0xFFFF)
            data++;
    }
    else if ((data >> 16) != 0xFFFF)
    {
        data += 0x10000;
    }
    SetGameStat(stat, data);
}
'''

card = 'src/trainer_card.c'
add_include(card, 'title_defense.h')
if 'PrintLocalBattleRecord' in read(card):
    stop('nuove righe della card gia presenti')
marker = 'static void PrintLinkBattleResultsOnCard(void)\n{'
edit(card, re.escape(marker),
'''static const u8 sText_ChampBattles[] = _("CHAMP BATTLES");
static const u8 sText_GymBattles[] = _("GYM BATTLES");

static void PrintLocalBattleRecord(u8 row, bool8 frontCity)
{
    u32 record = TitleDefense_GetBattleRecord(frontCity);
    u16 wins = record & 0xFFFF;
    u16 losses = record >> 16;

    ConvertIntToDecimalStringN(gStringVar1, min(wins, 9999), STR_CONV_MODE_LEFT_ALIGN, 4);
    ConvertIntToDecimalStringN(gStringVar2, min(losses, 9999), STR_CONV_MODE_LEFT_ALIGN, 4);
    StringExpandPlaceholders(gStringVar4, gText_WinsLosses);
    PrintStatOnBackOfCard(row, frontCity ? sText_GymBattles : sText_ChampBattles,
                         gStringVar4, sTrainerCardTextColors);
}

static void PrintLinkBattleResultsOnCard(void)
{
    if (sData->cardType == CARD_TYPE_FRLG && !sData->isLink)
    {
        PrintLocalBattleRecord(1, FALSE);
        return;
    }''')
marker = 'static void PrintTradesStringOnCard(void)\n{'
edit(card, re.escape(marker),
'''static void PrintTradesStringOnCard(void)
{
    if (sData->cardType == CARD_TYPE_FRLG && !sData->isLink)
    {
        PrintLocalBattleRecord(2, TRUE);
        return;
    }''')

for p, s in prepared.items():
    p.write_text(s)
print('OK: CHAMP BATTLES e GYM BATTLES con W/L; vittorie da campione recuperate')
