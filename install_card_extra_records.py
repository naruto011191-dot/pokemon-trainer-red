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
def include(path, header):
    line = '#include "' + header + '"'
    if line not in read(path):
        edit(path, r'(?m)^#include "global.h"$', '#include "global.h"\n' + line)

module = Path('src/card_extra_records.c')
header = Path('include/card_extra_records.h')
if module.exists() or header.exists():
    stop('modulo gia presente')
card = 'src/trainer_card.c'
if 'PrintLocalBattleRecord' not in read(card):
    stop('applica prima install_card_battle_records.py')

stats = 'include/constants/game_stat.h'
for name, value in re.findall(r'(?m)^#define\s+(GAME_STAT_\w+)\s+(0x[0-9A-Fa-f]+|\d+)\b', read(stats)):
    if int(value, 0) in (57, 58):
        stop('statistica gia assegnata: ' + name)
edit(stats, r'(?m)^#define NUM_USED_GAME_STATS[ \t]+57[^\n]*$',
     '#define GAME_STAT_TIME_BATTLE_RECORD  57\n'
     '#define GAME_STAT_TOWER_LEADERS_TIME  58\n'
     '#define NUM_USED_GAME_STATS           59')
if not re.search(r'(?m)^#define\s+NUM_GAME_STATS\s+64\b', read(stats)):
    stop('dimensione delle statistiche inattesa')

common = 'include/constants/flags.h'
frlg = 'include/constants/flags_frlg.h'
old_names = ('FLAG_0x024', 'FLAG_UNUSED_0x024')
tokens = re.compile(r'\b(?:' + '|'.join(old_names) + r')\b')
for root in ('include', 'src', 'data'):
    for p in Path(root).rglob('*'):
        if not p.is_file() or p.suffix not in ('.h', '.c', '.inc', '.s', '.json', '.pory'):
            continue
        for n, line in enumerate(p.read_text(errors='replace').splitlines(), 1):
            if not tokens.search(line):
                continue
            if p in (Path(common), Path(frlg)) and re.match(
                    r'^\s*#define\s+(?:FLAG_0x024|FLAG_UNUSED_0x024)\b', line):
                continue
            stop(f'flag 0x024 usato in {p}:{n}')
for path in (common, frlg):
    for name, value in re.findall(r'(?m)^#define\s+(FLAG_\w+)\s+(0x[0-9a-fA-F]+)\b', read(path)):
        if int(value, 16) == 0x24 and name not in old_names:
            stop('flag 0x024 gia assegnato a ' + name)
edit(frlg, r'(?m)^#define\s+FLAG_0x024\s+0x024[^\n]*$',
     '#define FLAG_CARD_EXTRA_RECORDS_INITIALIZED  0x024')
edit(common, r'(?m)^#define\s+FLAG_UNUSED_0x024\s+0x24[^\n]*$',
     '// 0x024 reserved for FLAG_CARD_EXTRA_RECORDS_INITIALIZED.')

tower = 'src/trainer_tower.c'
if not re.search(r'(?m)^#define GYM_TOWER_RECORD_ID\s+254\b', read(tower)):
    stop('identificativo del ramo GYM BATTLE diverso dal previsto')
prepared[header] = '''#ifndef GUARD_CARD_EXTRA_RECORDS_H
#define GUARD_CARD_EXTRA_RECORDS_H

void CardExtras_StartTimeBattle(void);
void CardExtras_FinishTimeBattle(void);
u32 CardExtras_GetTimeBattleRecord(void);
void CardExtras_CaptureTowerTime(void);
u32 CardExtras_GetTowerTime(void);

#endif
'''
prepared[module] = '''#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "overworld.h"
#include "card_extra_records.h"
#include "constants/game_stat.h"
#include "constants/trainer_tower.h"

#define CARD_GYM_TOWER_ID 254

static bool8 sTimeBattlePending;

static void InitCardExtraRecords(void)
{
    u32 wins;
    if (FlagGet(FLAG_CARD_EXTRA_RECORDS_INITIALIZED))
        return;
    wins = GetGameStat(GAME_STAT_LINK_BATTLE_WINS);
    if (wins > 0xFFFF)
        wins = 0xFFFF;
    SetGameStat(GAME_STAT_TIME_BATTLE_RECORD, wins);
    SetGameStat(GAME_STAT_TOWER_LEADERS_TIME, TRAINER_TOWER_MAX_TIME);
    FlagSet(FLAG_CARD_EXTRA_RECORDS_INITIALIZED);
}

void CardExtras_StartTimeBattle(void)
{
    sTimeBattlePending = TRUE;
}

void CardExtras_FinishTimeBattle(void)
{
    u32 record;
    if (!sTimeBattlePending)
        return;
    sTimeBattlePending = FALSE;
    if (gBattleOutcome != B_OUTCOME_WON && gBattleOutcome != B_OUTCOME_LOST)
        return;
    InitCardExtraRecords();
    record = GetGameStat(GAME_STAT_TIME_BATTLE_RECORD);
    if (gBattleOutcome == B_OUTCOME_WON)
    {
        if ((record & 0xFFFF) != 0xFFFF)
            record++;
    }
    else if ((record >> 16) != 0xFFFF)
    {
        record += 0x10000;
    }
    SetGameStat(GAME_STAT_TIME_BATTLE_RECORD, record);
}

u32 CardExtras_GetTimeBattleRecord(void)
{
    InitCardExtraRecords();
    return GetGameStat(GAME_STAT_TIME_BATTLE_RECORD);
}

void CardExtras_CaptureTowerTime(void)
{
    InitCardExtraRecords();
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    // The Gym branch shares the Single slot, identified by roster id 254.
    if (gSaveBlock1Ptr->trainerTower[CHALLENGE_TYPE_SINGLE].unk9 == CARD_GYM_TOWER_ID)
    {
        u32 time = gSaveBlock1Ptr->trainerTower[CHALLENGE_TYPE_SINGLE].bestTime;
        if (time < GetGameStat(GAME_STAT_TOWER_LEADERS_TIME))
            SetGameStat(GAME_STAT_TOWER_LEADERS_TIME, time);
    }
#endif
}

u32 CardExtras_GetTowerTime(void)
{
    CardExtras_CaptureTowerTime();
    return GetGameStat(GAME_STAT_TOWER_LEADERS_TIME);
}
'''

colosseum = 'src/colosseum_challenger.c'
include(colosseum, 'card_extra_records.h')
s = read(colosseum)
start = s.find('void Colosseum_PrepareBattle(void)')
if start < 0:
    stop('preparazione Colosseo mancante')
end = s.find('\n}', start)
block = s[start:end]
if block.count('    InitTrainerBattleParameter();') != 1:
    stop('preparazione Colosseo inattesa')
edit(colosseum, re.escape(block), block.replace(
    '    InitTrainerBattleParameter();',
    '    CardExtras_StartTimeBattle();\n    InitTrainerBattleParameter();'))

setup = 'src/battle_setup.c'
include(setup, 'card_extra_records.h')
edit(setup, r'(?m)^[ \t]*TitleDefense_FinishFanClubBattle\(\);[ \t]*$',
     '    TitleDefense_FinishFanClubBattle();\n'
     '    CardExtras_FinishTimeBattle();')

include(tower, 'card_extra_records.h')
edit(tower, re.escape('    if (TRAINER_TOWER.unk9 != sTrainerTowerState->data.id)'),
     '    CardExtras_CaptureTowerTime();\n'
     '    if (TRAINER_TOWER.unk9 != sTrainerTowerState->data.id)')
edit(tower, re.escape('    TRAINER_TOWER.checkedFinalTime = TRUE;'),
     '    TRAINER_TOWER.checkedFinalTime = TRUE;\n'
     '    CardExtras_CaptureTowerTime();')

include(card, 'card_extra_records.h')
include(card, 'constants/trainer_tower.h')
marker = 'static void PrintBerryCrushStringOnCard(void)\n{'
edit(card, re.escape(marker),
'''static const u8 sText_TimeBattles[] = _("TIME BATTLES");
static const u8 sText_TowerLeaders[] = _("TOWER LEADERS");
static const u8 sText_NoTowerRecord[] = _("--:--.--");
static const u8 sText_TowerRecordTime[] = _("{STR_VAR_1}:{STR_VAR_2}.{STR_VAR_3}");

static void PrintTimeBattleRecord(void)
{
    u32 record = CardExtras_GetTimeBattleRecord();
    u16 wins = record & 0xFFFF;
    u16 losses = record >> 16;
    ConvertIntToDecimalStringN(gStringVar1, min(wins, 9999), STR_CONV_MODE_LEFT_ALIGN, 4);
    ConvertIntToDecimalStringN(gStringVar2, min(losses, 9999), STR_CONV_MODE_LEFT_ALIGN, 4);
    StringExpandPlaceholders(gStringVar4, gText_WinsLosses);
    PrintStatOnBackOfCard(3, sText_TimeBattles, gStringVar4, sTrainerCardTextColors);
}

static void PrintTowerLeadersRecord(void)
{
    u32 time = CardExtras_GetTowerTime();
    if (time >= TRAINER_TOWER_MAX_TIME)
    {
        StringCopy(gStringVar4, sText_NoTowerRecord);
    }
    else
    {
        ConvertIntToDecimalStringN(gStringVar1, time / 3600, STR_CONV_MODE_LEADING_ZEROS, 2);
        ConvertIntToDecimalStringN(gStringVar2, time / 60 % 60, STR_CONV_MODE_LEADING_ZEROS, 2);
        ConvertIntToDecimalStringN(gStringVar3, (time % 60) * 168 / 100, STR_CONV_MODE_LEADING_ZEROS, 2);
        StringExpandPlaceholders(gStringVar4, sText_TowerRecordTime);
    }
    PrintStatOnBackOfCard(4, sText_TowerLeaders, gStringVar4, sTrainerCardStatColors);
}

static void PrintBerryCrushStringOnCard(void)
{
    if (sData->cardType == CARD_TYPE_FRLG && !sData->isLink)
    {
        PrintTowerLeadersRecord();
        return;
    }''')
marker = 'static void PrintUnionStringOnCard(void)\n{'
edit(card, re.escape(marker),
'''static void PrintUnionStringOnCard(void)
{
    if (sData->cardType == CARD_TYPE_FRLG && !sData->isLink)
    {
        PrintTimeBattleRecord();
        return;
    }''')

for p, s in prepared.items():
    p.write_text(s)
print('OK: TIME BATTLES W/L e TOWER LEADERS tempo; Time Board invariato')
