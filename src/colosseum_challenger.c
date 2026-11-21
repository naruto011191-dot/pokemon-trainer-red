#include "global.h"
#include "card_extra_records.h"
#include "constants/items.h"
#include "overworld.h"
#include "constants/game_stat.h"
#include "battle_setup.h"
#include "event_data.h"
#include "random.h"
#include "colosseum_challenger.h"
#include "constants/battle_setup.h"
#include "constants/event_objects.h"
#include "constants/opponents_frlg.h"
#include "constants/vars.h"

struct ColosseumChallenger
{
    u16 trainerId;
    u16 objectGfxId;
};

static const struct ColosseumChallenger sColosseumChallengers[] =
{
    { TRAINER_COLOSSEUM_MAGMA_M,  OBJ_EVENT_GFX_MAGMA_MEMBER_M },
    { TRAINER_COLOSSEUM_MAGMA_F,  OBJ_EVENT_GFX_MAGMA_MEMBER_F },
    { TRAINER_COLOSSEUM_AQUA_M,   OBJ_EVENT_GFX_AQUA_MEMBER_M },
    { TRAINER_COLOSSEUM_AQUA_F,   OBJ_EVENT_GFX_AQUA_MEMBER_F },
    { TRAINER_COLOSSEUM_ROCKET_M, OBJ_EVENT_GFX_ROCKET_M },
    { TRAINER_COLOSSEUM_ROCKET_F, OBJ_EVENT_GFX_ROCKET_F },
    { TRAINER_GIOVANNI_ISLE_CLEAR, OBJ_EVENT_GFX_GIOVANNI },
    { TRAINER_COLOSSEUM_MAXIE,    OBJ_EVENT_GFX_MAXIE },
    { TRAINER_COLOSSEUM_ARCHIE,   OBJ_EVENT_GFX_ARCHIE },
    { TRAINER_COLOSSEUM_BRENDAN,  OBJ_EVENT_GFX_RIVAL_BRENDAN_NORMAL },
    { TRAINER_COLOSSEUM_MAY,      OBJ_EVENT_GFX_RIVAL_MAY_NORMAL },
    { TRAINER_COLOSSEUM_WALLY,    OBJ_EVENT_GFX_WALLY },
    { TRAINER_COLOSSEUM_JANINE,   OBJ_EVENT_GFX_JANINE },
    { TRAINER_COLOSSEUM_ETHAN,    OBJ_EVENT_GFX_ETHAN },
    { TRAINER_COLOSSEUM_SILVER,   OBJ_EVENT_GFX_SILVER },
};

static const struct ColosseumChallenger *GetCurrentChallenger(void)
{
    u16 trainerId = VarGet(VAR_COLOSSEUM_CHALLENGER);
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sColosseumChallengers); i++)
    {
        if (sColosseumChallengers[i].trainerId == trainerId)
            return &sColosseumChallengers[i];
    }

    return &sColosseumChallengers[0];
}

void Colosseum_SelectChallenger(void)
{
    u32 index = RandomUniform(
        RNG_TITLE_DEFENSE_CHALLENGER,
        0,
        ARRAY_COUNT(sColosseumChallengers) - 1
    );

    VarSet(
        VAR_COLOSSEUM_CHALLENGER,
        sColosseumChallengers[index].trainerId
    );

    VarSet(
        VAR_OBJ_GFX_ID_0,
        sColosseumChallengers[index].objectGfxId
    );
}

void Colosseum_PrepareBattle(void)
{
    const struct ColosseumChallenger *challenger =
        GetCurrentChallenger();

    CardExtras_StartTimeBattle();
    InitTrainerBattleParameter();

    TRAINER_BATTLE_PARAM.mode =
        TRAINER_BATTLE_SINGLE_NO_INTRO_TEXT;

    TRAINER_BATTLE_PARAM.playMusicA = TRUE;

    TRAINER_BATTLE_PARAM.opponentA =
        challenger->trainerId;

    TRAINER_BATTLE_PARAM.opponentB =
        TRAINER_NONE;
}

// Bits 3-31: unclaimed rewards; bits 0-2: selected reward (0 = not drawn).
static u32 LoadColosseumRewards(void)
{
    if (!FlagGet(FLAG_COLOSSEUM_REWARDS_INITIALIZED))
    {
        SetGameStat(GAME_STAT_COLOSSEUM_REWARDS, 0);
        FlagSet(FLAG_COLOSSEUM_REWARDS_INITIALIZED);
    }
    return GetGameStat(GAME_STAT_COLOSSEUM_REWARDS);
}

void ColosseumRewards_AddWin(void)
{
    u32 data = LoadColosseumRewards();
    if ((data >> 3) < 0x1FFFFFFF)
        SetGameStat(GAME_STAT_COLOSSEUM_REWARDS, data + 8);
}

u16 ColosseumRewards_HasPending(void)
{
    return (LoadColosseumRewards() >> 3) != 0;
}

static const u16 sColosseumRewardItems[] = {
    ITEM_RARE_CANDY, ITEM_LUXURY_BALL, ITEM_MAX_REVIVE,
    ITEM_PP_UP, ITEM_PP_MAX
};

static u16 RollColosseumRewardIndex(void)
{
    u16 roll;

    do {
        roll = Random();
    } while (roll >= 65500);
    roll %= 100;

    return roll < 22 ? 1 : roll < 44 ? 2
         : roll < 66 ? 3 : roll < 88 ? 4 : 5;
}

u16 ColosseumRewards_RollItem(void)
{
    return sColosseumRewardItems[RollColosseumRewardIndex() - 1];
}

u16 ColosseumRewards_PrepareItem(void)
{
    u32 data = LoadColosseumRewards();
    u16 selected = data & 7;

    if (!(data >> 3))
        return ITEM_NONE;
    if (selected < 1 || selected > ARRAY_COUNT(sColosseumRewardItems))
    {
        selected = RollColosseumRewardIndex();
        SetGameStat(GAME_STAT_COLOSSEUM_REWARDS, (data & ~7) | selected);
    }
    return sColosseumRewardItems[selected - 1];
}

void ColosseumRewards_Consume(void)
{
    u32 data = LoadColosseumRewards();
    if (data >> 3)
        SetGameStat(GAME_STAT_COLOSSEUM_REWARDS, (data & ~7) - 8);
}
