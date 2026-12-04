#include "global.h"
#include "birth_rogue.h"
#include "battle_setup.h"
#include "event_data.h"
#include "random.h"
#include "rtc.h"

#if IS_FRLG
static const struct
{
    enum Species species;
    enum Species mega;
} sRogueMegas[] =
{
    {SPECIES_GENGAR, SPECIES_GENGAR_MEGA},
    {SPECIES_AERODACTYL, SPECIES_AERODACTYL_MEGA},
    {SPECIES_SCIZOR, SPECIES_SCIZOR_MEGA},
    {SPECIES_HERACROSS, SPECIES_HERACROSS_MEGA},
    {SPECIES_HOUNDOOM, SPECIES_HOUNDOOM_MEGA},
    {SPECIES_ABSOL, SPECIES_ABSOL_MEGA},
    {SPECIES_MAWILE, SPECIES_MAWILE_MEGA},
    {SPECIES_SABLEYE, SPECIES_SABLEYE_MEGA},
    {SPECIES_AGGRON, SPECIES_AGGRON_MEGA},
};

enum RogueState
{
    ROGUE_NOT_UNLOCKED,
    ROGUE_ACTIVE,
    ROGUE_REWARD_PENDING,
    ROGUE_REWARD_CLAIMED,
};

#define ROGUE_STATE_SIGNATURE 0xA700
#define ROGUE_STATE_MASK 0xFFC0
#define ROGUE_PROFILE_MASK 0xF
#define ROGUE_STATE_SHIFT 4
#define ROGUE_UNKNOWN_WIN_DAY 0xFFFF

static enum RogueState GetRogueState(void)
{
    u16 value = VarGet(VAR_BIRTH_ROGUE_STATE);
    if ((value & ROGUE_STATE_MASK) != ROGUE_STATE_SIGNATURE
     || (value & ROGUE_PROFILE_MASK) >= ARRAY_COUNT(sRogueMegas))
        return ROGUE_NOT_UNLOCKED;

    return (value >> ROGUE_STATE_SHIFT) & 3;
}

static u16 GetRogueProfile(void)
{
    return VarGet(VAR_BIRTH_ROGUE_STATE) & ROGUE_PROFILE_MASK;
}

static void SetRogueState(enum RogueState state, u16 index)
{
    VarSet(VAR_BIRTH_ROGUE_STATE, ROGUE_STATE_SIGNATURE | (state << ROGUE_STATE_SHIFT) | index);
}

static u16 GetRogueDay(void)
{
    struct SiiRtcInfo rtc;
    RtcGetInfo(&rtc);
    u32 month = ConvertBcdToBinary(rtc.month);
    if (RtcGetErrorStatus() != 0 || month < 1 || month > MONTH_COUNT || rtc.day == 0 || RtcCheckInfo(&rtc) != 0)
        return 0;

    return RtcGetDayCount(&rtc) + 1;
}
#endif

bool32 BirthRogue_CanMeetCelio(void)
{
#if IS_FRLG
    return (FlagGet(FLAG_FOUGHT_DEOXYS) || FlagGet(FLAG_DEOXYS_FLEW_AWAY))
        && FlagGet(FLAG_FOUGHT_BIRTH_ISLAND_LATIOS)
        && FlagGet(FLAG_FOUGHT_BIRTH_ISLAND_LATIAS);
#else
    return FALSE;
#endif
}

void BirthRogue_RefreshDaily(void)
{
#if IS_FRLG
    enum RogueState state = GetRogueState();
    if (state != ROGUE_REWARD_PENDING && state != ROGUE_REWARD_CLAIMED)
        return;

    u16 today = GetRogueDay();
    if (today == 0)
        return;

    u16 lastWin = VarGet(VAR_BIRTH_ROGUE_LAST_WIN_DAY);
    if (lastWin == ROGUE_UNKNOWN_WIN_DAY)
    {
        VarSet(VAR_BIRTH_ROGUE_LAST_WIN_DAY, today);
        return;
    }

    if (state == ROGUE_REWARD_CLAIMED && today > lastWin)
    {
        u16 previous = GetRogueProfile();
        u16 next = RandomUniform(RNG_NONE, 0, ARRAY_COUNT(sRogueMegas) - 2);
        if (next >= previous)
            next++;
        SetRogueState(ROGUE_ACTIVE, next);
    }
#endif
}

void BirthRogue_TryUnlock(void)
{
    gSpecialVar_Result = FALSE;
#if IS_FRLG
    if (BirthRogue_CanMeetCelio() && GetRogueState() == ROGUE_NOT_UNLOCKED)
    {
        VarSet(VAR_BIRTH_ROGUE_LAST_WIN_DAY, 0);
        SetRogueState(ROGUE_ACTIVE, RandomUniform(RNG_NONE, 0, ARRAY_COUNT(sRogueMegas) - 1));
        gSpecialVar_Result = TRUE;
    }
#endif
}

enum Species BirthRogue_GetVisibleSpecies(void)
{
#if IS_FRLG
    if (GetRogueState() == ROGUE_ACTIVE && BirthRogue_CanMeetCelio())
        return sRogueMegas[GetRogueProfile()].species;
#endif
    return SPECIES_NONE;
}

u16 BirthRogue_GetRewardPending(void)
{
#if IS_FRLG
    BirthRogue_RefreshDaily();
    return GetRogueState() == ROGUE_REWARD_PENDING;
#else
    return FALSE;
#endif
}

u16 BirthRogue_GetActiveSpecies(void)
{
    BirthRogue_RefreshDaily();
    return BirthRogue_GetVisibleSpecies();
}

u16 BirthRogue_StartBattle(void)
{
#if IS_FRLG
    if ((u8)gSaveBlock1Ptr->location.mapGroup != MAP_GROUP(MAP_BIRTH_ISLAND_EXTERIOR_FRLG)
     || (u8)gSaveBlock1Ptr->location.mapNum != MAP_NUM(MAP_BIRTH_ISLAND_EXTERIOR_FRLG)
     || BirthRogue_GetVisibleSpecies() == SPECIES_NONE)
        return FALSE;

    u16 index = GetRogueProfile();
    return BattleSetup_StartRogueMegaBattle(sRogueMegas[index].species, sRogueMegas[index].mega);
#else
    return FALSE;
#endif
}

void BirthRogue_RecordVictory(void)
{
    gSpecialVar_Result = FALSE;
#if IS_FRLG
    if (GetRogueState() != ROGUE_ACTIVE)
        return;

    u16 today = GetRogueDay();
    u16 lastWin = VarGet(VAR_BIRTH_ROGUE_LAST_WIN_DAY);
    VarSet(VAR_BIRTH_ROGUE_LAST_WIN_DAY, today == 0 ? ROGUE_UNKNOWN_WIN_DAY : max(today, lastWin));
    SetRogueState(ROGUE_REWARD_PENDING, GetRogueProfile());
    gSpecialVar_Result = TRUE;
#endif
}

void BirthRogue_RecordRewardClaim(void)
{
#if IS_FRLG
    if (GetRogueState() == ROGUE_REWARD_PENDING)
    {
        SetRogueState(ROGUE_REWARD_CLAIMED, GetRogueProfile());
        BirthRogue_RefreshDaily();
    }
#endif
}
