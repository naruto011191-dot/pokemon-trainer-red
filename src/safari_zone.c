#include "global.h"
#include "battle.h"
#include "berry.h"
#include "item.h"
#include "item_menu.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "overworld.h"
#include "main.h"
#include "pokeblock.h"
#include "safari_zone.h"
#include "script.h"
#include "string_util.h"
#include "tv.h"
#include "constants/game_stat.h"
#include "field_screen_effect.h"

struct PokeblockFeeder
{
    /*0x00*/ s16 x;
    /*0x02*/ s16 y;
    /*0x04*/ u8 mapNum;
    /*0x05*/ u8 stepCounter;
    /*0x06*/ u8 mapGroup;
    /*0x07*/ struct Pokeblock pokeblock;
};

#define NUM_POKEBLOCK_FEEDERS 10

extern const u8 SafariZone_EventScript_TimesUp[];
extern const u8 SafariZone_EventScript_RetirePrompt[];
extern const u8 SafariZone_EventScript_OutOfBallsMidBattle[];
extern const u8 SafariZone_EventScript_OutOfBalls[];

EWRAM_DATA u8 gNumSafariBalls = 0;
EWRAM_DATA u16 gSafariZoneStepCounter = 0;
EWRAM_DATA static u8 sSafariZoneCaughtMons = 0;
EWRAM_DATA static u8 sSafariZonePkblkUses = 0;
EWRAM_DATA static struct PokeblockFeeder sPokeblockFeeders[NUM_POKEBLOCK_FEEDERS] = {0};

static void ClearAllPokeblockFeeders(void);
static void DecrementFeederStepCounters(void);

bool32 GetSafariZoneFlag(void)
{
    return FlagGet(FLAG_SYS_SAFARI_MODE);
}

void SetSafariZoneFlag(void)
{
    FlagSet(FLAG_SYS_SAFARI_MODE);
}

void ResetSafariZoneFlag(void)
{
    FlagClear(FLAG_SYS_SAFARI_MODE);
}

void EnterSafariMode(void)
{
    IncrementGameStat(GAME_STAT_ENTERED_SAFARI_ZONE);
    SetSafariZoneFlag();
    ClearAllPokeblockFeeders();
    gNumSafariBalls = 30;
    if (IS_FRLG)
        gSafariZoneStepCounter = 999;
    else
        gSafariZoneStepCounter = 500;
    sSafariZoneCaughtMons = 0;
    sSafariZonePkblkUses = 0;
}

void ExitSafariMode(void)
{
    TryPutSafariFanClubOnAir(sSafariZoneCaughtMons, sSafariZonePkblkUses);
    ResetSafariZoneFlag();
    ClearAllPokeblockFeeders();
    gNumSafariBalls = 0;
    gSafariZoneStepCounter = 0;
}

bool8 SafariZoneTakeStep(void)
{
    if (IS_FRLG || GetSafariZoneFlag())
        DecrementFeederStepCounters();

    // Infinite Safari Zone: walking no longer ends the session.
    return FALSE;
}

void SafariZoneRetirePrompt(void)
{
    ScriptContext_SetupScript(SafariZone_EventScript_RetirePrompt);
}

void CB2_EndSafariBattle(void)
{
    sSafariZonePkblkUses += gBattleResults.pokeblockThrows;
    if (gBattleOutcome == B_OUTCOME_CAUGHT)
        sSafariZoneCaughtMons++;
    if (gNumSafariBalls != 0)
    {
        SetMainCallback2(CB2_ReturnToField);
    }
    else if (gBattleOutcome == B_OUTCOME_NO_SAFARI_BALLS)
    {
        RunScriptImmediately(SafariZone_EventScript_OutOfBallsMidBattle);
        WarpIntoMap();
        gFieldCallback = FieldCB_ReturnToFieldNoScriptCheckMusic;
        SetMainCallback2(CB2_LoadMap);
    }
    else if (gBattleOutcome == B_OUTCOME_CAUGHT)
    {
        ScriptContext_SetupScript(SafariZone_EventScript_OutOfBalls);
        ScriptContext_Stop();
        SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
    }
}

static void ClearPokeblockFeeder(u8 index)
{
    memset(&sPokeblockFeeders[index], 0, sizeof(struct PokeblockFeeder));
}

static void ClearAllPokeblockFeeders(void)
{
    memset(sPokeblockFeeders, 0, sizeof(sPokeblockFeeders));
}

bool32 IsJohennSafariArea(void)
{
    if (IS_FRLG)
    {
        switch (((u16)(u8)gSaveBlock1Ptr->location.mapGroup << 8)
              | (u8)gSaveBlock1Ptr->location.mapNum)
        {
        case MAP_SAFARI_ZONE_LOW_LEFT:
        case MAP_SAFARI_ZONE_LOW_MID:
        case MAP_SAFARI_ZONE_LOW_RIGHT:
        case MAP_SAFARI_ZONE_TOP_LEFT:
        case MAP_SAFARI_ZONE_TOP_MID:
        case MAP_SAFARI_ZONE_TOP_RIGHT:
            return TRUE;
        }
    }
    return FALSE;
}

static struct PokeblockFeeder *FindActiveFeeder(s16 x, s16 y, u8 distance)
{
    for (u32 i = 0; i < NUM_POKEBLOCK_FEEDERS; i++)
    {
        struct PokeblockFeeder *feeder = &sPokeblockFeeders[i];
        if (feeder->stepCounter != 0
         && feeder->mapGroup == (u8)gSaveBlock1Ptr->location.mapGroup
         && feeder->mapNum == (u8)gSaveBlock1Ptr->location.mapNum
         && abs(x - feeder->x) + abs(y - feeder->y) <= distance)
            return feeder;
    }
    return NULL;
}

static struct PokeblockFeeder *FindActiveFeederInFront(void)
{
    s16 x, y;

    GetXYCoordsOneStepInFrontOfPlayer(&x, &y);
    return FindActiveFeeder(x, y, 0);
}

void GetPokeblockFeederInFront(void)
{
    struct PokeblockFeeder *feeder = FindActiveFeederInFront();

    gSpecialVar_Result = 0xFFFF;
    if (feeder != NULL)
    {
        gSpecialVar_Result = feeder - sPokeblockFeeders;
        StringCopy(gStringVar1, gPokeblockNames[feeder->pokeblock.color]);
    }
}

void GetPokeblockFeederWithinRange(void)
{
    s16 x, y;
    struct PokeblockFeeder *feeder;

    PlayerGetDestCoords(&x, &y);
    feeder = FindActiveFeeder(x, y, 5);
    gSpecialVar_Result = feeder == NULL ? 0xFFFF : feeder - sPokeblockFeeders;
}

// unused
struct Pokeblock *SafariZoneGetPokeblockInFront(void)
{
    GetPokeblockFeederInFront();

    if (gSpecialVar_Result == 0xFFFF)
        return NULL;
    else
        return &sPokeblockFeeders[gSpecialVar_Result].pokeblock;
}

struct Pokeblock *SafariZoneGetActivePokeblock(void)
{
    GetPokeblockFeederWithinRange();

    if (gSpecialVar_Result == 0xFFFF)
        return NULL;
    else
        return &sPokeblockFeeders[gSpecialVar_Result].pokeblock;
}

static struct PokeblockFeeder *FindFreeFeeder(void)
{
    for (u32 i = 0; i < NUM_POKEBLOCK_FEEDERS; i++)
    {
        if (sPokeblockFeeders[i].stepCounter == 0)
            return &sPokeblockFeeders[i];
    }
    return NULL;
}

static void ActivateFeeder(struct PokeblockFeeder *feeder, struct Pokeblock pokeblock, u8 steps)
{
    GetXYCoordsOneStepInFrontOfPlayer(&feeder->x, &feeder->y);
    feeder->mapGroup = gSaveBlock1Ptr->location.mapGroup;
    feeder->mapNum = gSaveBlock1Ptr->location.mapNum;
    feeder->pokeblock = pokeblock;
    feeder->stepCounter = steps;
}

void SafariZoneActivatePokeblockFeeder(u8 pkblId)
{
    struct PokeblockFeeder *feeder = FindFreeFeeder();

    if (feeder != NULL)
        ActivateFeeder(feeder, gSaveBlock1Ptr->pokeblocks[pkblId], 100);
}

#if IS_FRLG
bool32 HasJohennFeederBerry(void)
{
    return FindActiveFeederInFront() != NULL;
}

bool32 TryPlaceJohennFeederBerry(void)
{
    enum Item item = gSpecialVar_ItemId;
    enum BerryId berryId = ItemIdToBerryType(item);
    struct PokeblockFeeder *feeder = FindFreeFeeder();

    if (!IsJohennSafariArea() || berryId == BERRY_ID_NONE || feeder == NULL
     || FindActiveFeederInFront() != NULL || !RemoveBagItem(item, 1))
        return FALSE;

    const struct BerryInfo *berry = GetBerryInfo(berryId);
    ActivateFeeder(feeder, (struct Pokeblock){
        .spicy = berry->spicy,
        .dry = berry->dry,
        .sweet = berry->sweet,
        .bitter = berry->bitter,
        .sour = berry->sour,
    }, 150);
    CopyItemName(item, gStringVar1);
    return TRUE;
}
#endif

static void DecrementFeederStepCounters(void)
{
    u8 i;

    for (i = 0; i < NUM_POKEBLOCK_FEEDERS; i++)
    {
        if (sPokeblockFeeders[i].stepCounter != 0)
        {
            sPokeblockFeeders[i].stepCounter--;
            if (sPokeblockFeeders[i].stepCounter == 0)
                ClearPokeblockFeeder(i);
        }
    }
}

// unused
bool8 GetInFrontFeederPokeblockAndSteps(void)
{
    GetPokeblockFeederInFront();

    if (gSpecialVar_Result == 0xFFFF)
    {
        return FALSE;
    }

    ConvertIntToDecimalStringN(gStringVar2,
        sPokeblockFeeders[gSpecialVar_Result].stepCounter,
        STR_CONV_MODE_LEADING_ZEROS, 3);

    return TRUE;
}
