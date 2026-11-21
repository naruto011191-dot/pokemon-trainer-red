#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "battle_transition.h"
#include "event_data.h"
#include "johto_battle_net.h"
#include "main.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "script_pokemon_util.h"
#include "task.h"
#include "constants/opponents.h"

#define SPECIAL_BATTLE_JOHTO_BATTLE_NET 0xFE
#define TYPE_TEAM_MAX 4

static const u8 sBattleNetTypes[] =
{
    TYPE_NORMAL, TYPE_FIGHTING, TYPE_FLYING, TYPE_POISON, TYPE_GROUND, TYPE_ROCK,
    TYPE_BUG, TYPE_GHOST, TYPE_STEEL, TYPE_FIRE, TYPE_WATER, TYPE_GRASS,
    TYPE_ELECTRIC, TYPE_PSYCHIC, TYPE_ICE, TYPE_DRAGON, TYPE_DARK, TYPE_FAIRY,
};

static const u16 sBattleNetLeaders[] =
{
    TRAINER_JOHTO_LEADER_FALKNER, TRAINER_JOHTO_LEADER_BUGSY,
    TRAINER_JOHTO_LEADER_WHITNEY, TRAINER_JOHTO_LEADER_MORTY,
    TRAINER_JOHTO_LEADER_CHUCK, TRAINER_JOHTO_LEADER_JASMINE,
    TRAINER_JOHTO_LEADER_PRYCE, TRAINER_JOHTO_LEADER_CLAIR,
};

bool32 IsJohtoBattleNetBattle(void)
{
    return !(gBattleTypeFlags & (BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_RECORDED_LINK))
        && gBattleScripting.specialTrainerBattleType == SPECIAL_BATTLE_JOHTO_BATTLE_NET;
}

bool32 HasJohtoBattleNetAccess(void)
{
    for (u32 badge = 0; badge < ARRAY_COUNT(sBattleNetLeaders); badge++)
        if (!HasJohtoBadge(badge))
            return FALSE;
    return TRUE;
}

static u32 GetBattleNetPartyAverage(void)
{
    u32 total = 0;
    u32 count = 0;

    for (u32 i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        if (species == SPECIES_NONE || species == SPECIES_EGG)
            continue;
        total += GetMonData(mon, MON_DATA_LEVEL);
        count++;
    }

    return count ? total / count : 0;
}

static bool32 BuildBattleNetTypeTeam(u32 type, u32 average)
{
    u16 team[TYPE_TEAM_MAX];
    u32 teamSize = RandomUniform(RNG_NONE, 2, TYPE_TEAM_MAX);
    u32 eligible = 0;
    u32 levelGap = RandomUniform(RNG_NONE, 2, 5);
    u32 level = average > 5 + levelGap ? average - levelGap : 5;

    // Reservoir sampling keeps the team distinct without allocating a species pool.
    for (u32 species = 1; species < NUM_SPECIES; species++)
    {
        const struct SpeciesInfo *info = &gSpeciesInfo[species];
        if (!IsSpeciesEnabled(species) || GET_BASE_SPECIES_ID(species) != species
         || (info->types[0] != type && info->types[1] != type)
         || info->isFrontierBanned || info->isRestrictedLegendary
         || info->isSubLegendary || info->isMythical)
            continue;

        u32 slot = eligible < teamSize ? eligible : RandomUniform(RNG_NONE, 0, eligible);
        if (slot < teamSize)
            team[slot] = species;
        eligible++;
    }

    if (eligible == 0)
        return FALSE;

    ZeroEnemyPartyMons();
    for (u32 slot = 0; slot < min(teamSize, eligible); slot++)
        CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][slot], team[slot], level, Random32(), OTID_STRUCT_RANDOM_NO_SHINY, 15);

    return TRUE;
}

static void ReturnFromBattleNet(void)
{
    gBattleScripting.specialTrainerBattleType = 0xFF;
    ResetTrainerOpponentIds();
    HealPlayerParty();
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void Task_StartBattleNet(u8 taskId)
{
    if (IsBattleTransitionDone())
    {
        gMain.savedCallback = ReturnFromBattleNet;
        SetMainCallback2(CB2_InitBattle);
        DestroyTask(taskId);
    }
}

bool32 StartJohtoBattleNet(void)
{
    u32 mode = gSpecialVar_0x8004;
    u32 choice = gSpecialVar_0x8005;
    u32 average = GetBattleNetPartyAverage();
    u16 opponent;
    u8 taskId;

    if (average == 0 || !HasJohtoBattleNetAccess())
        return FALSE;

    if (mode == JOHTO_BATTLE_NET_LEADER && choice < ARRAY_COUNT(sBattleNetLeaders))
        opponent = sBattleNetLeaders[choice];
    else if (mode == JOHTO_BATTLE_NET_TYPE && choice < ARRAY_COUNT(sBattleNetTypes))
        opponent = TRAINER_JOHTO_BATTLE_NET;
    else
        return FALSE;

    taskId = CreateTask(Task_StartBattleNet, 1);
    if (taskId == TASK_NONE)
        return FALSE;
    if (mode == JOHTO_BATTLE_NET_TYPE && !BuildBattleNetTypeTeam(sBattleNetTypes[choice], average))
    {
        DestroyTask(taskId);
        return FALSE;
    }

    InitTrainerBattleParameter();
    TRAINER_BATTLE_PARAM.opponentA = opponent;
    gBattleScripting.specialTrainerBattleType = SPECIAL_BATTLE_JOHTO_BATTLE_NET;
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    HealPlayerParty();
    PlayMapChosenOrBattleBGM(0);
    BattleTransition_StartOnField(GetSpecialBattleTransition(B_TRANSITION_GROUP_B_TOWER));
    return TRUE;
}
