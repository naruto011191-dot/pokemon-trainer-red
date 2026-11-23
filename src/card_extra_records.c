#include "global.h"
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

u32 CardExtras_GetGymTowerTime(void)
{
    CardExtras_CaptureTowerTime();
    return GetGameStat(GAME_STAT_TOWER_LEADERS_TIME);
}
