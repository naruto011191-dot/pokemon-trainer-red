#include "global.h"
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
    { TRAINER_COLOSSEUM_JANINE,   OBJ_EVENT_GFX_LASS_FRLG },
    { TRAINER_COLOSSEUM_ETHAN,    OBJ_EVENT_GFX_ETHAN },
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

    InitTrainerBattleParameter();

    TRAINER_BATTLE_PARAM.mode =
        TRAINER_BATTLE_SINGLE_NO_INTRO_TEXT;

    TRAINER_BATTLE_PARAM.playMusicA = TRUE;

    TRAINER_BATTLE_PARAM.opponentA =
        challenger->trainerId;

    TRAINER_BATTLE_PARAM.opponentB =
        TRAINER_NONE;
}
