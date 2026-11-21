#include "global.h"
#include "battle.h"
#include "bug_contest.h"
#include "event_data.h"
#include "item.h"
#include "main.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "script.h"
#include "string_util.h"
#include "constants/battle.h"
#include "constants/items.h"

#define BUG_CONTEST_DURATION (60 * 60 * 8)
#define BUG_CONTEST_BALLS 30
#define BUG_CONTEST_MAX_CATCHES (PARTY_SIZE - 1)

extern const u8 BugContest_EventScript_Finish[];
extern const u8 BugContest_EventScript_Forfeit[];
extern const u8 BugContest_EventScript_Retire[];

static EWRAM_DATA struct Pokemon sOriginalParty[PARTY_SIZE] = {0};
static EWRAM_DATA struct Pokemon sContestCatches[BUG_CONTEST_MAX_CATCHES] = {0};
static u32 sContestStart;
static u16 sOriginalBalls;
static u8 sCatchCount;
static bool8 sEastGate;
static bool8 sActive;
static bool8 sFinishing;
static bool8 sDefeated;

bool32 IsBugContestActive(void)
{
    return sActive;
}

u16 StartBugContest(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    if (sActive || GetMonData(&party[0], MON_DATA_SPECIES_OR_EGG) == SPECIES_NONE
     || GetMonData(&party[0], MON_DATA_IS_EGG) || GetMonData(&party[0], MON_DATA_HP) == 0)
        return 1;
    if (!CheckFreePokemonStorageSpace())
        return 2;

    sOriginalBalls = CountTotalItemQuantityInBag(ITEM_SPORT_BALL);
    if (!AddBagItem(ITEM_SPORT_BALL, BUG_CONTEST_BALLS))
        return 3;

    memcpy(sOriginalParty, party, sizeof(sOriginalParty));
    for (u32 i = 1; i < PARTY_SIZE; i++)
        ZeroMonData(&party[i]);
    CalculatePlayerPartyCount();

    sCatchCount = 0;
    sEastGate = gSpecialVar_0x8004 != 0;
    sActive = TRUE;
    sFinishing = FALSE;
    sDefeated = FALSE;
    sContestStart = gMain.vblankCounter1;
    return 0;
}

void BugContestRecordBattle(void)
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    if (gBattleOutcome == B_OUTCOME_CAUGHT
     && sCatchCount < BUG_CONTEST_MAX_CATCHES
     && GetMonData(&party[1], MON_DATA_SPECIES) != SPECIES_NONE)
    {
        CopyMon(&sContestCatches[sCatchCount++], &party[1], sizeof(struct Pokemon));
        ZeroMonData(&party[1]);
        CalculatePlayerPartyCount();
    }

    sDefeated = gBattleOutcome == B_OUTCOME_LOST || gBattleOutcome == B_OUTCOME_DREW
        || GetMonData(&party[0], MON_DATA_HP) == 0;
}

bool32 BugContestCheckFinish(void)
{
    if (!sActive || sFinishing)
        return FALSE;
    if (sDefeated || GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_HP) == 0)
        ScriptContext_SetupScript(BugContest_EventScript_Forfeit);
    else if (sCatchCount == BUG_CONTEST_MAX_CATCHES
          || gMain.vblankCounter1 - sContestStart >= BUG_CONTEST_DURATION
          || CountTotalItemQuantityInBag(ITEM_SPORT_BALL) <= sOriginalBalls)
        ScriptContext_SetupScript(BugContest_EventScript_Finish);
    else
        return FALSE;

    return TRUE;
}

void BugContestRetire(void)
{
    ScriptContext_SetupScript(BugContest_EventScript_Retire);
}

u16 ShowBugContestCatches(void)
{
    sFinishing = TRUE;
    if (sCatchCount != 0)
    {
        ZeroPlayerPartyMons();
        memcpy(gParties[B_TRAINER_PLAYER], sContestCatches, sCatchCount * sizeof(struct Pokemon));
        CalculatePlayerPartyCount();
    }
    return sCatchCount;
}

u16 JudgeBugContestCatch(void)
{
    static const u16 first[] = {ITEM_MOON_STONE, ITEM_SUN_STONE, ITEM_LEAF_STONE};
    static const u16 second[] = {ITEM_FIRE_STONE, ITEM_THUNDER_STONE, ITEM_WATER_STONE};
    static const u16 third[] = {ITEM_ORAN_BERRY, ITEM_CHERI_BERRY, ITEM_PERSIM_BERRY,
                               ITEM_PECHA_BERRY, ITEM_RAWST_BERRY, ITEM_ASPEAR_BERRY, ITEM_CHESTO_BERRY};
    u16 index = gSpecialVar_0x8004;
    u16 hp, roll;
    struct Pokemon *mon;

    if (index >= sCatchCount)
        return 0;
    mon = &sContestCatches[index];
    if (CopyMonToPC(mon) != MON_GIVEN_TO_PC)
        return 0;

    StringCopy(gStringVar1, GetSpeciesName(GetMonData(mon, MON_DATA_SPECIES)));
    hp = GetMonData(mon, MON_DATA_MAX_HP);
    roll = Random() % 100;
    if (hp >= 48 || (hp == 47 && roll < 75))
    {
        gSpecialVar_0x8005 = first[Random() % ARRAY_COUNT(first)];
        return 1;
    }
    if (hp == 47 || (hp >= 41 && roll < 50))
    {
        gSpecialVar_0x8005 = second[Random() % ARRAY_COUNT(second)];
        return 2;
    }
    gSpecialVar_0x8005 = third[Random() % ARRAY_COUNT(third)];
    return 3;
}

u16 EndBugContest(void)
{
    u16 balls;
    if (!sActive)
        return FALSE;

    balls = CountTotalItemQuantityInBag(ITEM_SPORT_BALL);
    if (balls > sOriginalBalls)
        RemoveBagItem(ITEM_SPORT_BALL, balls - sOriginalBalls);

    memcpy(gParties[B_TRAINER_PLAYER], sOriginalParty, sizeof(sOriginalParty));
    CalculatePlayerPartyCount();
    sActive = FALSE;
    sFinishing = FALSE;
    return sEastGate;
}
