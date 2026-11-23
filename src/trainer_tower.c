#include "global.h"
#include "card_extra_records.h"
#include "data.h"
#include "battle.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle_transition.h"
#include "easy_chat.h"
#include "event_data.h"
#include "item.h"
#include "johto_battle_net.h"
#include "malloc.h"
#include "menu.h"
#include "overworld.h"
#include "sound.h"
#include "strings.h"
#include "string_util.h"
#include "trainer_tower.h"
#include "pokemon.h"
#include "constants/species.h"
#include "util.h"
#include "constants/event_objects.h"
#include "constants/game_stat.h"
#include "constants/items.h"
#include "constants/layouts.h"
#include "constants/songs.h"
#include "constants/trainers.h"
#include "constants/trainer_tower.h"

#define CURR_FLOOR sTrainerTowerState->data.floors[sTrainerTowerState->floorIdx]
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
#define IS_STAR_TOWER (gSaveBlock1Ptr->towerChallengeId == CHALLENGE_MENU_STAR)
#define TOWER_LAYOUT_CHALLENGE (IS_STAR_TOWER ? CHALLENGE_TYPE_DOUBLE : gSaveBlock1Ptr->towerChallengeId)
#define TRAINER_TOWER gSaveBlock1Ptr->trainerTower[TOWER_LAYOUT_CHALLENGE]
#else
#define IS_STAR_TOWER FALSE
#endif

struct TrainerTowerOpponent
{
    /* 0x00 */ u8 name[11];
    /* 0x0C */ u16 speechWin[6];
    /* 0x18 */ u16 speechLose[6];
    /* 0x24 */ u16 speechWin2[6];
    /* 0x30 */ u16 speechLose2[6];
    /* 0x3C */ u8 battleType;
    /* 0x3D */ u8 facilityClass;
    /* 0x3E */ u8 textColor;
    const struct StarTowerFloor *starFloor;
    u8 floorIdx;
};

struct SinglesTrainerInfo
{
    u16 objGfx;
    u8 facilityClass;
    bool8 gender;
};

struct DoublesTrainerInfo
{
    u16 objGfx1;
    u16 objGfx2;
    u8 facilityClass;
    bool8 gender1;
    bool8 gender2;
};

struct TrainerEncounterMusicPairs
{
    u8 facilityClass;
    u8 musicId;
};

static EWRAM_DATA struct TrainerTowerState * sTrainerTowerState = NULL;
static EWRAM_DATA struct TrainerTowerOpponent * sTrainerTowerOpponent = NULL;

static void SetUpTrainerTowerDataStruct(void);
static void FreeTrainerTowerDataStruct(void);
static void InitTrainerTowerFloor(void);
static void SetTrainerTowerNPCGraphics(void);
static void TT_ConvertEasyChatMessageToString(u16 *ecWords, u8 *dest);
static void BufferTowerOpponentSpeech(void);
static void TrainerTowerGetOpponentTextColor(u8 battleType, u8 facilityClass);
static void DoTrainerTowerBattle(void);
static void TrainerTowerGetChallengeType(void);
static void TrainerTowerAddFloorCleared(void);
static void GetFloorAlreadyCleared(void);
static void StartTrainerTowerChallenge(void);
static void GetOwnerState(void);
static void GiveChallengePrize(void);
static void CheckFinalTime(void);
static void TrainerTowerResumeTimer(void);
static void TrainerTowerSetPlayerLost(void);
static void GetTrainerTowerChallengeStatus(void);
static void GetCurrentTime(void);
static void ShowResultsBoard(void);
static void CloseResultsBoard(void);
static void TrainerTowerGetDoublesEligiblity(void);
static void TrainerTowerGetNumFloors(void);
static void ShouldWarpToCounter(void);
static void PlayTrainerTowerEncounterMusic(void);
static void HasSpokenToOwner(void);
static void BuildEnemyParty(void);
static s32 GetPartyMaxLevel(void);
static void ValidateOrResetCurTrainerTowerRecord(void);
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
static u32 GetTrainerTowerRecordTime(u32 *);
static void SetTrainerTowerRecordTime(u32 *, u32);
#endif //FREE_TRAINER_TOWER

const u8 gText_XMinYZSec[] = _("{STR_VAR_1}MIN. {STR_VAR_2}.{STR_VAR_3}SEC.");

extern const u8 gText_TimeBoard[];


const u8 *const gTrainerTowerChallengeTypeTexts[NUM_TOWER_CHALLENGE_TYPES] =
{
    gText_Single,
    gText_Double,
    gText_Knockout,
    gText_Mixed
};

static const struct SinglesTrainerInfo sSingleBattleTrainerInfo[] = {
    {OBJ_EVENT_GFX_POKE_MANIAC_FRLG, FACILITY_CLASS_HEX_MANIAC,         MALE},
    {OBJ_EVENT_GFX_BOY,              FACILITY_CLASS_RICH_BOY,           MALE},
    {OBJ_EVENT_GFX_ROCKER,           FACILITY_CLASS_GUITARIST,          MALE},
    {OBJ_EVENT_GFX_ROCKER,           FACILITY_CLASS_KINDLER,            MALE},
    {OBJ_EVENT_GFX_POKE_MANIAC_FRLG, FACILITY_CLASS_BUG_MANIAC,         MALE},
    {OBJ_EVENT_GFX_BOY,              FACILITY_CLASS_SCHOOL_KID_M,       MALE},
    {OBJ_EVENT_GFX_WOMAN_1_FRLG,     FACILITY_CLASS_SCHOOL_KID_F,       FEMALE},
    {OBJ_EVENT_GFX_BALDING_MAN,      FACILITY_CLASS_POKEFAN_M,          MALE},
    {OBJ_EVENT_GFX_WOMAN_3_FRLG,     FACILITY_CLASS_POKEFAN_F,          FEMALE},
    {OBJ_EVENT_GFX_OLD_MAN_1,        FACILITY_CLASS_EXPERT_M,           MALE},
    {OBJ_EVENT_GFX_OLD_WOMAN_FRLG,   FACILITY_CLASS_EXPERT_F,           FEMALE},
    {OBJ_EVENT_GFX_COOLTRAINER_M,    FACILITY_CLASS_DRAGON_TAMER,       MALE},
    {OBJ_EVENT_GFX_LITTLE_BOY_FRLG,  FACILITY_CLASS_NINJA_BOY,          MALE},
    {OBJ_EVENT_GFX_CRUSH_GIRL,       FACILITY_CLASS_BATTLE_GIRL,        FEMALE},
    {OBJ_EVENT_GFX_BEAUTY_FRLG,      FACILITY_CLASS_PARASOL_LADY,       FEMALE},
    {OBJ_EVENT_GFX_FAT_MAN_FRLG,     FACILITY_CLASS_COLLECTOR,          MALE},
    {OBJ_EVENT_GFX_YOUNGSTER_FRLG,   FACILITY_CLASS_YOUNGSTER_FRLG,     MALE},
    {OBJ_EVENT_GFX_BUG_CATCHER_FRLG, FACILITY_CLASS_BUG_CATCHER_FRLG,   MALE},
    {OBJ_EVENT_GFX_LASS_FRLG,        FACILITY_CLASS_LASS_FRLG,          FEMALE},
    {OBJ_EVENT_GFX_SAILOR_FRLG,      FACILITY_CLASS_SAILOR_FRLG,        MALE},
    {OBJ_EVENT_GFX_CAMPER_FRLG,      FACILITY_CLASS_CAMPER_FRLG,        MALE},
    {OBJ_EVENT_GFX_PICNICKER_FRLG,   FACILITY_CLASS_PICNICKER_FRLG,     FEMALE},
    {OBJ_EVENT_GFX_POKE_MANIAC_FRLG, FACILITY_CLASS_POKEMANIAC,         MALE},
    {OBJ_EVENT_GFX_POKE_MANIAC_FRLG, FACILITY_CLASS_SUPER_NERD_FRLG,    MALE},
    {OBJ_EVENT_GFX_HIKER_FRLG,       FACILITY_CLASS_HIKER_FRLG,         MALE},
    {OBJ_EVENT_GFX_BIKER,            FACILITY_CLASS_BIKER_FRLG,         MALE},
    {OBJ_EVENT_GFX_POKE_MANIAC_FRLG, FACILITY_CLASS_BURGLAR_FRLG,       MALE},
    {OBJ_EVENT_GFX_BALDING_MAN,      FACILITY_CLASS_ENGINEER_FRLG,      MALE},
    {OBJ_EVENT_GFX_FISHER,           FACILITY_CLASS_FISHERMAN_FRLG,     MALE},
    {OBJ_EVENT_GFX_SWIMMER_M_LAND,   FACILITY_CLASS_SWIMMER_M_FRLG,     MALE},
    {OBJ_EVENT_GFX_BIKER,            FACILITY_CLASS_CUE_BALL_FRLG,      MALE},
    {OBJ_EVENT_GFX_BEAUTY_FRLG,      FACILITY_CLASS_BEAUTY_FRLG,        FEMALE},
    {OBJ_EVENT_GFX_SWIMMER_F_LAND,   FACILITY_CLASS_SWIMMER_F_FRLG,     FEMALE},
    {OBJ_EVENT_GFX_BOY,              FACILITY_CLASS_PSYCHIC_M_FRLG,     MALE},
    {OBJ_EVENT_GFX_ROCKER,           FACILITY_CLASS_ROCKER_FRLG,        MALE},
    {OBJ_EVENT_GFX_ROCKER,           FACILITY_CLASS_JUGGLER_FRLG,       MALE},
    {OBJ_EVENT_GFX_ROCKER,           FACILITY_CLASS_BIRD_KEEPER,        MALE},
    {OBJ_EVENT_GFX_BLACK_BELT_FRLG,  FACILITY_CLASS_BLACK_BELT_FRLG,    MALE},
    {OBJ_EVENT_GFX_SCIENTIST,        FACILITY_CLASS_SCIENTIST_FRLG,     MALE},
    {OBJ_EVENT_GFX_COOLTRAINER_M,    FACILITY_CLASS_COOLTRAINER_M_FRLG, MALE},
    {OBJ_EVENT_GFX_COOLTRAINER_F,    FACILITY_CLASS_COOLTRAINER_F_FRLG, FEMALE},
    {OBJ_EVENT_GFX_GENTLEMAN,        FACILITY_CLASS_GENTLEMAN_FRLG,     MALE},
    {OBJ_EVENT_GFX_WOMAN_1_FRLG,     FACILITY_CLASS_PSYCHIC_F_FRLG,     FEMALE},
    {OBJ_EVENT_GFX_CRUSH_GIRL,       FACILITY_CLASS_CRUSH_GIRL_FRLG,    FEMALE},
    {OBJ_EVENT_GFX_TUBER_F_FRLG,     FACILITY_CLASS_TUBER_FRLG,         FEMALE},
    {OBJ_EVENT_GFX_WOMAN_2_FRLG,     FACILITY_CLASS_PKMN_BREEDER_FRLG,  FEMALE},
    {OBJ_EVENT_GFX_CAMPER_FRLG,      FACILITY_CLASS_PKMN_RANGER_M_FRLG, MALE},
    {OBJ_EVENT_GFX_PICNICKER_FRLG,   FACILITY_CLASS_PKMN_RANGER_F_FRLG, FEMALE},
    {OBJ_EVENT_GFX_WOMAN_2_FRLG,     FACILITY_CLASS_AROMA_LADY_FRLG,    FEMALE},
    {OBJ_EVENT_GFX_HIKER_FRLG,       FACILITY_CLASS_RUIN_MANIAC,        MALE},
    {OBJ_EVENT_GFX_WOMAN_2_FRLG,     FACILITY_CLASS_LADY_FRLG,          FEMALE}
};

static const struct DoublesTrainerInfo sDoubleBattleTrainerInfo[] = {
    {OBJ_EVENT_GFX_BEAUTY_FRLG,      OBJ_EVENT_GFX_WOMAN_1_FRLG,     FACILITY_CLASS_SR_AND_JR,         FEMALE, FEMALE},
    {OBJ_EVENT_GFX_OLD_MAN_1,        OBJ_EVENT_GFX_OLD_WOMAN_FRLG,   FACILITY_CLASS_OLD_COUPLE,        MALE,   FEMALE},
    {OBJ_EVENT_GFX_LITTLE_GIRL_FRLG, OBJ_EVENT_GFX_LITTLE_GIRL_FRLG, FACILITY_CLASS_TWINS_FRLG,        FEMALE, FEMALE},
    {OBJ_EVENT_GFX_COOLTRAINER_M,    OBJ_EVENT_GFX_COOLTRAINER_F,    FACILITY_CLASS_COOL_COUPLE_FRLG,  MALE,   FEMALE},
    {OBJ_EVENT_GFX_BEAUTY_FRLG,      OBJ_EVENT_GFX_MAN,              FACILITY_CLASS_YOUNG_COUPLE_FRLG, FEMALE, MALE},
    {OBJ_EVENT_GFX_CRUSH_GIRL,       OBJ_EVENT_GFX_BLACK_BELT_FRLG,  FACILITY_CLASS_CRUSH_KIN_FRLG,    FEMALE, MALE},
    {OBJ_EVENT_GFX_SWIMMER_F_LAND,   OBJ_EVENT_GFX_TUBER_M_LAND,     FACILITY_CLASS_SIS_AND_BRO_FRLG,  FEMALE, MALE}
};

static const struct TrainerEncounterMusicPairs sTrainerEncounterMusicLUT[] = {
    {FACILITY_CLASS_AQUA_GRUNT_F,           TRAINER_ENCOUNTER_MUSIC_AQUA},
    {FACILITY_CLASS_RUNNING_TRIATHLETE_F,   TRAINER_ENCOUNTER_MUSIC_MALE},
    {FACILITY_CLASS_LEADER_BRAWLY,          TRAINER_ENCOUNTER_MUSIC_TWINS},
    {FACILITY_CLASS_MAGMA_LEADER_MAXIE,     TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {FACILITY_CLASS_POKEFAN_F,              TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {FACILITY_CLASS_PSYCHIC_M_FRLG,         TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {FACILITY_CLASS_PICNICKER_FRLG,         TRAINER_ENCOUNTER_MUSIC_COOL},
    {FACILITY_CLASS_GUITARIST,              TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {FACILITY_CLASS_RUNNING_TRIATHLETE_M,   TRAINER_ENCOUNTER_MUSIC_MALE},
    {FACILITY_CLASS_CAMPER_FRLG,            TRAINER_ENCOUNTER_MUSIC_TWINS},
    {FACILITY_CLASS_CYCLING_TRIATHLETE_F,   TRAINER_ENCOUNTER_MUSIC_TWINS},
    {FACILITY_CLASS_BEAUTY_FRLG,            TRAINER_ENCOUNTER_MUSIC_HIKER},
    {FACILITY_CLASS_INTERVIEWER,            TRAINER_ENCOUNTER_MUSIC_HIKER},
    {FACILITY_CLASS_YOUNGSTER_FRLG,         TRAINER_ENCOUNTER_MUSIC_RICH},
    {FACILITY_CLASS_MAGMA_GRUNT_F,          TRAINER_ENCOUNTER_MUSIC_SWIMMER},
    {FACILITY_CLASS_SUPER_NERD_FRLG,        TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {FACILITY_CLASS_ENGINEER_FRLG,          TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {FACILITY_CLASS_SAILOR_FRLG,            TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {FACILITY_CLASS_BUG_MANIAC,             TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {FACILITY_CLASS_KINDLER,                TRAINER_ENCOUNTER_MUSIC_HIKER},
    {FACILITY_CLASS_BATTLE_GIRL,            TRAINER_ENCOUNTER_MUSIC_MAGMA},
    {FACILITY_CLASS_COLLECTOR,              TRAINER_ENCOUNTER_MUSIC_MAGMA},
    {FACILITY_CLASS_NINJA_BOY,              TRAINER_ENCOUNTER_MUSIC_MAGMA},
    {FACILITY_CLASS_PARASOL_LADY,           TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {FACILITY_CLASS_EXPERT_F,               TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {FACILITY_CLASS_RICH_BOY,               TRAINER_ENCOUNTER_MUSIC_RICH},
    {FACILITY_CLASS_HEX_MANIAC,             TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {FACILITY_CLASS_SWIMMER_F_FRLG,         TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {FACILITY_CLASS_CYCLING_TRIATHLETE_M,   TRAINER_ENCOUNTER_MUSIC_GIRL},
    {FACILITY_CLASS_SWIMMER_M_FRLG,         TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {FACILITY_CLASS_DRAGON_TAMER,           TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {FACILITY_CLASS_BIKER_FRLG,             TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {FACILITY_CLASS_SWIMMING_TRIATHLETE_M,  TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS},
    {FACILITY_CLASS_CUE_BALL_FRLG,          TRAINER_ENCOUNTER_MUSIC_COOL},
    {FACILITY_CLASS_SWIMMING_TRIATHLETE_F,  TRAINER_ENCOUNTER_MUSIC_MALE},
    {FACILITY_CLASS_POKEMANIAC,             TRAINER_ENCOUNTER_MUSIC_GIRL},
    {FACILITY_CLASS_BUG_CATCHER_FRLG,       TRAINER_ENCOUNTER_MUSIC_MALE},
    {FACILITY_CLASS_OLD_COUPLE,             TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {FACILITY_CLASS_LEADER_ROXANNE,         TRAINER_ENCOUNTER_MUSIC_TWINS},
    {FACILITY_CLASS_BURGLAR_FRLG,           TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {FACILITY_CLASS_SCHOOL_KID_M,           TRAINER_ENCOUNTER_MUSIC_MALE},
    {FACILITY_CLASS_LEADER_TATE_AND_LIZA,   TRAINER_ENCOUNTER_MUSIC_INTENSE},
    {FACILITY_CLASS_POKEFAN_M,              TRAINER_ENCOUNTER_MUSIC_MALE},
    {FACILITY_CLASS_EXPERT_M,               TRAINER_ENCOUNTER_MUSIC_COOL},
    {FACILITY_CLASS_MAGMA_GRUNT_M,          TRAINER_ENCOUNTER_MUSIC_HIKER},
    {FACILITY_CLASS_SR_AND_JR,              TRAINER_ENCOUNTER_MUSIC_HIKER},
    {FACILITY_CLASS_LASS_FRLG,              TRAINER_ENCOUNTER_MUSIC_MALE},
    {FACILITY_CLASS_SCHOOL_KID_F,           TRAINER_ENCOUNTER_MUSIC_MALE},
    {FACILITY_CLASS_FISHERMAN_FRLG,         TRAINER_ENCOUNTER_MUSIC_GIRL},
    {FACILITY_CLASS_HIKER_FRLG,             TRAINER_ENCOUNTER_MUSIC_SWIMMER},
    {FACILITY_CLASS_ELITE_FOUR_SIDNEY,      TRAINER_ENCOUNTER_MUSIC_FEMALE},
    {FACILITY_CLASS_ELITE_FOUR_PHOEBE,      TRAINER_ENCOUNTER_MUSIC_MALE}
};

static const struct WindowTemplate sTimeBoardWindowTemplate[] = {
    {
        .bg = 0,
        .tilemapLeft = 3,
        .tilemapTop = 1,
        .width = 27,
        .height = 18,
        .paletteNum = 15,
        .baseBlock = 0x001
    }, DUMMY_WIN_TEMPLATE
};

static const u32 sUnusedValue = 112;

static const u8 sTextColors[3] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};

bool32 HasStarTowerAccess(void)
{
    if (!HasJohtoBattleNetAccess())
        return FALSE;
    for (u32 i = 0; i < ARRAY_COUNT(gBadgeFlags); i++)
        if (!FlagGet(gBadgeFlags[i]))
            return FALSE;
    return TRUE;
}

static void (*const sTrainerTowerFunctions[])(void) = {
    [TRAINER_TOWER_FUNC_INIT_FLOOR]             = InitTrainerTowerFloor,
    [TRAINER_TOWER_FUNC_GET_SPEECH]             = BufferTowerOpponentSpeech,
    [TRAINER_TOWER_FUNC_DO_BATTLE]              = DoTrainerTowerBattle,
    [TRAINER_TOWER_FUNC_GET_CHALLENGE_TYPE]     = TrainerTowerGetChallengeType,
    [TRAINER_TOWER_FUNC_CLEARED_FLOOR]          = TrainerTowerAddFloorCleared,
    [TRAINER_TOWER_FUNC_GET_FLOOR_CLEARED]      = GetFloorAlreadyCleared,
    [TRAINER_TOWER_FUNC_START_CHALLENGE]        = StartTrainerTowerChallenge,
    [TRAINER_TOWER_FUNC_GET_OWNER_STATE]        = GetOwnerState,
    [TRAINER_TOWER_FUNC_GIVE_PRIZE]             = GiveChallengePrize,
    [TRAINER_TOWER_FUNC_CHECK_FINAL_TIME]       = CheckFinalTime,
    [TRAINER_TOWER_FUNC_RESUME_TIMER]           = TrainerTowerResumeTimer,
    [TRAINER_TOWER_FUNC_SET_LOST]               = TrainerTowerSetPlayerLost,
    [TRAINER_TOWER_FUNC_GET_CHALLENGE_STATUS]   = GetTrainerTowerChallengeStatus,
    [TRAINER_TOWER_FUNC_GET_TIME]               = GetCurrentTime,
    [TRAINER_TOWER_FUNC_SHOW_RESULTS]           = ShowResultsBoard,
    [TRAINER_TOWER_FUNC_CLOSE_RESULTS]          = CloseResultsBoard,
    [TRAINER_TOWER_FUNC_CHECK_DOUBLES]          = TrainerTowerGetDoublesEligiblity,
    [TRAINER_TOWER_FUNC_GET_NUM_FLOORS]         = TrainerTowerGetNumFloors,
    [TRAINER_TOWER_FUNC_SHOULD_WARP_TO_COUNTER] = ShouldWarpToCounter,
    [TRAINER_TOWER_FUNC_ENCOUNTER_MUSIC]        = PlayTrainerTowerEncounterMusic,
    [TRAINER_TOWER_FUNC_GET_BEAT_CHALLENGE]     = HasSpokenToOwner
};

// - 1 excludes Mixed challenge, which just uses one of the 3 other types
static const u16 sFloorLayouts[MAX_TRAINER_TOWER_FLOORS][NUM_TOWER_CHALLENGE_TYPES - 1] = {
    {LAYOUT_TRAINER_TOWER_1F, LAYOUT_TRAINER_TOWER_1F_DOUBLES, LAYOUT_TRAINER_TOWER_1F_KNOCKOUT},
    {LAYOUT_TRAINER_TOWER_2F, LAYOUT_TRAINER_TOWER_2F_DOUBLES, LAYOUT_TRAINER_TOWER_2F_KNOCKOUT},
    {LAYOUT_TRAINER_TOWER_3F, LAYOUT_TRAINER_TOWER_3F_DOUBLES, LAYOUT_TRAINER_TOWER_3F_KNOCKOUT},
    {LAYOUT_TRAINER_TOWER_4F, LAYOUT_TRAINER_TOWER_4F_DOUBLES, LAYOUT_TRAINER_TOWER_4F_KNOCKOUT},
    {LAYOUT_TRAINER_TOWER_5F, LAYOUT_TRAINER_TOWER_5F_DOUBLES, LAYOUT_TRAINER_TOWER_5F_KNOCKOUT},
    {LAYOUT_TRAINER_TOWER_6F, LAYOUT_TRAINER_TOWER_6F_DOUBLES, LAYOUT_TRAINER_TOWER_6F_KNOCKOUT},
    {LAYOUT_TRAINER_TOWER_7F, LAYOUT_TRAINER_TOWER_7F_DOUBLES, LAYOUT_TRAINER_TOWER_7F_KNOCKOUT},
    {LAYOUT_TRAINER_TOWER_8F, LAYOUT_TRAINER_TOWER_8F_DOUBLES, LAYOUT_TRAINER_TOWER_8F_KNOCKOUT}
};

static const u16 sPrizeList[] = {
    ITEM_HP_UP,
    ITEM_PROTEIN,
    ITEM_IRON,
    ITEM_CARBOS,
    ITEM_CALCIUM,
    ITEM_ZINC,
    ITEM_BRIGHT_POWDER,
    ITEM_WHITE_HERB,
    ITEM_MENTAL_HERB,
    ITEM_CHOICE_BAND,
    ITEM_RARE_CANDY,
    ITEM_SCOPE_LENS,
    ITEM_RARE_CANDY,
    ITEM_RARE_CANDY,
    ITEM_RARE_CANDY
};

static const u16 sTrainerTowerEncounterMusic[] = {
    [TRAINER_ENCOUNTER_MUSIC_MALE]        = MUS_RG_ENCOUNTER_BOY,
    [TRAINER_ENCOUNTER_MUSIC_FEMALE]      = MUS_RG_ENCOUNTER_GIRL,
    [TRAINER_ENCOUNTER_MUSIC_GIRL]        = MUS_RG_ENCOUNTER_GIRL,
    [TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS]  = MUS_RG_ENCOUNTER_ROCKET,
    [TRAINER_ENCOUNTER_MUSIC_INTENSE]     = MUS_RG_ENCOUNTER_BOY,
    [TRAINER_ENCOUNTER_MUSIC_COOL]        = MUS_RG_ENCOUNTER_BOY,
    [TRAINER_ENCOUNTER_MUSIC_AQUA]        = MUS_RG_ENCOUNTER_ROCKET,
    [TRAINER_ENCOUNTER_MUSIC_MAGMA]       = MUS_RG_ENCOUNTER_ROCKET,
    [TRAINER_ENCOUNTER_MUSIC_SWIMMER]     = MUS_RG_ENCOUNTER_BOY,
    [TRAINER_ENCOUNTER_MUSIC_TWINS]       = MUS_RG_ENCOUNTER_GIRL,
    [TRAINER_ENCOUNTER_MUSIC_ELITE_FOUR]  = MUS_RG_ENCOUNTER_BOY,
    [TRAINER_ENCOUNTER_MUSIC_HIKER]       = MUS_RG_ENCOUNTER_BOY,
    [TRAINER_ENCOUNTER_MUSIC_INTERVIEWER] = MUS_RG_ENCOUNTER_BOY,
    [TRAINER_ENCOUNTER_MUSIC_RICH]        = MUS_RG_ENCOUNTER_BOY
};

// The trainer only uses two Pokemon from the encoded pool, based on the current floor
static const u8 sSingleBattleChallengeMonIdxs[MAX_TRAINER_TOWER_FLOORS][2] = {
    {0, 2},
    {1, 3},
    {2, 4},
    {3, 5},
    {4, 1},
    {5, 2},
    {0, 3},
    {1, 4}
};

// Each trainer only uses one Pokemon from the encoded pool, based on the current floor
static const u8 sDoubleBattleChallengeMonIdxs[MAX_TRAINER_TOWER_FLOORS][2] = {
    {0, 1},
    {1, 3},
    {2, 0},
    {3, 4},
    {4, 2},
    {5, 2},
    {0, 3},
    {1, 5}
};

// Each trainer only uses one Pokemon from the encoded pool, based on the current floor
static const u8 sKnockoutChallengeMonIdxs[MAX_TRAINER_TOWER_FLOORS][3] = {
    {0, 2, 4},
    {1, 3, 5},
    {2, 3, 1},
    {3, 4, 0},
    {4, 1, 2},
    {5, 0, 3},
    {0, 5, 2},
    {1, 4, 5}
};

extern const struct EReaderTrainerTowerSetSubstruct gTrainerTowerLocalHeader;
extern const struct TrainerTowerFloor *const gTrainerTowerFloors[][MAX_TRAINER_TOWER_FLOORS];


// GYM BATTLE: alternate Single roster; saveblock layout unchanged.
#define GYM_TOWER_RECORD_ID 254
#define IS_GYM_TOWER (gSaveBlock1Ptr->towerChallengeId == CHALLENGE_TYPE_SINGLE && gSaveBlock1Ptr->trainerTower[CHALLENGE_TYPE_SINGLE].unk9 == GYM_TOWER_RECORD_ID)

struct GymTowerLeader
{
    u8 name[11];
    u16 gfx;
    u16 pic;
    u16 species[PARTY_SIZE];
};

static const struct GymTowerLeader sGymTowerLeaders[] =
{
    {_("BROCK"), OBJ_EVENT_GFX_BROCK, TRAINER_PIC_LEADER_BROCK_FRLG, {SPECIES_GOLEM, SPECIES_RELICANTH, SPECIES_OMASTAR, SPECIES_KABUTOPS, SPECIES_RAMPARDOS, SPECIES_ONIX}},
    {_("MISTY"), OBJ_EVENT_GFX_MISTY, TRAINER_PIC_LEADER_MISTY_FRLG, {SPECIES_STARMIE, SPECIES_QUAGSIRE, SPECIES_LAPRAS, SPECIES_LANTURN, SPECIES_FLOATZEL, SPECIES_MILOTIC}},
    {_("LT. SURGE"), OBJ_EVENT_GFX_LT_SURGE, TRAINER_PIC_LEADER_LT_SURGE_FRLG, {SPECIES_RAICHU, SPECIES_MAGNEZONE, SPECIES_ELECTRODE, SPECIES_ELECTABUZZ, SPECIES_MANECTRIC, SPECIES_ELECTIVIRE}},
    {_("ERIKA"), OBJ_EVENT_GFX_ERIKA, TRAINER_PIC_LEADER_ERIKA_FRLG, {SPECIES_JUMPLUFF, SPECIES_TANGROWTH, SPECIES_ROSERADE, SPECIES_BELLOSSOM, SPECIES_VICTREEBEL, SPECIES_SHIFTRY}},
    {_("KOGA"), OBJ_EVENT_GFX_KOGA, TRAINER_PIC_LEADER_KOGA_FRLG, {SPECIES_ARIADOS, SPECIES_TOXICROAK, SPECIES_WEEZING, SPECIES_VENOMOTH, SPECIES_DRAPION, SPECIES_CROBAT}},
    {_("SABRINA"), OBJ_EVENT_GFX_SABRINA, TRAINER_PIC_LEADER_SABRINA_FRLG, {SPECIES_ALAKAZAM, SPECIES_MR_MIME, SPECIES_JYNX, SPECIES_WOBBUFFET, SPECIES_GALLADE, SPECIES_ESPEON}},
    {_("BLAINE"), OBJ_EVENT_GFX_BLAINE, TRAINER_PIC_LEADER_BLAINE_FRLG, {SPECIES_MAGCARGO, SPECIES_MAGMORTAR, SPECIES_HOUNDOOM, SPECIES_RAPIDASH, SPECIES_CAMERUPT, SPECIES_TORKOAL}},
    {_("BLU"), OBJ_EVENT_GFX_BLUE, TRAINER_PIC_CHAMPION_RIVAL_FRLG, {SPECIES_EXEGGUTOR, SPECIES_MACHAMP, SPECIES_ARCANINE, SPECIES_RHYPERIOR, SPECIES_TYRANITAR, SPECIES_PIDGEOT}},
};

static const u8 *const sGymTowerSpeeches[][TRAINER_TOWER_TEXT_AFTER + 1] =
{
    {
        [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("The higher we climb,\nthe harder the rock gets!"),
        [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("My team held firm to the end!"),
        [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You cracked my defense!"),
        [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Keep climbing.\nYou've got solid footing."),
    },
    {
        [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("Ready to dive in?\nMy team sets a fast pace!"),
        [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("You couldn't keep up!"),
        [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You turned the tide on me!"),
        [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Catch your breath.\nThe next floor is waiting."),
    },
    {
        [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("This tower's about to\nget a power surge!"),
        [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("That's a clean knockout, kid!"),
        [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You shorted out my whole team!"),
        [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Move out, Trainer!\nYou've earned the next floor."),
    },
    {
        [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("I hope you've saved some\nenergy for my team."),
        [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("My team had time to blossom."),
        [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You cut through my strategy."),
        [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Take a moment to rest\nbefore you go upstairs."),
    },
    {
        [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("Let's see how you handle\na little poison."),
        [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("The poison did its work."),
        [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You saw through every trick."),
        [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Stay alert on the way up.\nYou've come this far."),
    },
    {
        [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("I wondered when you\nwould reach this floor."),
        [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("I knew when to strike."),
        [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("I didn't foresee that move."),
        [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("The next battle is yours\nto figure out."),
    },
    {
        [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("The heat rises as you\nclimb this tower!"),
        [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("My fire is still burning!"),
        [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You put out my fire!"),
        [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Keep going! You've still\ngot one floor to climb."),
    },
    {
        [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("You made it to my floor!\nShow me what you've got."),
        [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("I've still got the edge!"),
        [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You earned that win!"),
        [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Go on up to the roof.\nYou've earned it."),
    },
};

STATIC_ASSERT(ARRAY_COUNT(sGymTowerSpeeches) == ARRAY_COUNT(sGymTowerLeaders), GymTowerSpeechCount);

// GYM_TOWER_EXPLICIT_MOVESETS
static const u16 sGymTowerMoves[8][PARTY_SIZE][4] =
{
    {
        {MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_EXPLOSION, MOVE_SUCKER_PUNCH},
        {MOVE_WATERFALL, MOVE_HEAD_SMASH, MOVE_EARTHQUAKE, MOVE_YAWN},
        {MOVE_SURF, MOVE_POWER_GEM, MOVE_ICE_BEAM, MOVE_SHELL_SMASH},
        {MOVE_WATERFALL, MOVE_STONE_EDGE, MOVE_AQUA_JET, MOVE_SWORDS_DANCE},
        {MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_ZEN_HEADBUTT},
        {MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK},
    },
    {
        {MOVE_SURF, MOVE_PSYCHIC, MOVE_ICE_BEAM, MOVE_THUNDERBOLT},
        {MOVE_EARTHQUAKE, MOVE_WATERFALL, MOVE_ICE_PUNCH, MOVE_RECOVER},
        {MOVE_SURF, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_BODY_SLAM},
        {MOVE_SURF, MOVE_THUNDERBOLT, MOVE_ICE_BEAM, MOVE_THUNDER_WAVE},
        {MOVE_WATERFALL, MOVE_ICE_PUNCH, MOVE_CRUNCH, MOVE_AQUA_JET},
        {MOVE_SURF, MOVE_ICE_BEAM, MOVE_RECOVER, MOVE_DRAGON_PULSE},
    },
    {
        {MOVE_THUNDERBOLT, MOVE_GRASS_KNOT, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT},
        {MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE},
        {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_TAUNT, MOVE_LIGHT_SCREEN},
        {MOVE_THUNDERBOLT, MOVE_ICE_PUNCH, MOVE_CROSS_CHOP, MOVE_THUNDER_WAVE},
        {MOVE_THUNDERBOLT, MOVE_FLAMETHROWER, MOVE_VOLT_SWITCH, MOVE_SNARL},
        {MOVE_THUNDER_PUNCH, MOVE_ICE_PUNCH, MOVE_EARTHQUAKE, MOVE_CROSS_CHOP},
    },
    {
        {MOVE_ACROBATICS, MOVE_SEED_BOMB, MOVE_SLEEP_POWDER, MOVE_SWORDS_DANCE},
        {MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_ANCIENT_POWER, MOVE_SLEEP_POWDER},
        {MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_SHADOW_BALL, MOVE_SLEEP_POWDER},
        {MOVE_GIGA_DRAIN, MOVE_MOONBLAST, MOVE_QUIVER_DANCE, MOVE_SLEEP_POWDER},
        {MOVE_LEAF_BLADE, MOVE_POISON_JAB, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE},
        {MOVE_LEAF_BLADE, MOVE_NIGHT_SLASH, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE},
    },
    {
        {MOVE_POISON_JAB, MOVE_LEECH_LIFE, MOVE_SUCKER_PUNCH, MOVE_STICKY_WEB},
        {MOVE_DRAIN_PUNCH, MOVE_POISON_JAB, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE},
        {MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER, MOVE_THUNDERBOLT, MOVE_WILL_O_WISP},
        {MOVE_BUG_BUZZ, MOVE_SLUDGE_BOMB, MOVE_QUIVER_DANCE, MOVE_SLEEP_POWDER},
        {MOVE_POISON_JAB, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE},
        {MOVE_BRAVE_BIRD, MOVE_CROSS_POISON, MOVE_U_TURN, MOVE_ROOST},
    },
    {
        {MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_CALM_MIND},
        {MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_THUNDERBOLT, MOVE_ENCORE},
        {MOVE_ICE_BEAM, MOVE_PSYCHIC, MOVE_LOVELY_KISS, MOVE_NASTY_PLOT},
        {MOVE_COUNTER, MOVE_MIRROR_COAT, MOVE_ENCORE, MOVE_DESTINY_BOND},
        {MOVE_CLOSE_COMBAT, MOVE_PSYCHO_CUT, MOVE_LEAF_BLADE, MOVE_NIGHT_SLASH},
        {MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_SHADOW_BALL, MOVE_CALM_MIND},
    },
    {
        {MOVE_FLAMETHROWER, MOVE_POWER_GEM, MOVE_EARTH_POWER, MOVE_SHELL_SMASH},
        {MOVE_FLAMETHROWER, MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_PSYCHIC},
        {MOVE_FLAMETHROWER, MOVE_DARK_PULSE, MOVE_NASTY_PLOT, MOVE_SLUDGE_BOMB},
        {MOVE_FLARE_BLITZ, MOVE_MEGAHORN, MOVE_HIGH_HORSEPOWER, MOVE_QUICK_ATTACK},
        {MOVE_FLAMETHROWER, MOVE_EARTH_POWER, MOVE_ROCK_SLIDE, MOVE_YAWN},
        {MOVE_FLAMETHROWER, MOVE_BODY_PRESS, MOVE_EARTH_POWER, MOVE_YAWN},
    },
    {
        {MOVE_PSYCHIC, MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER},
        {MOVE_DYNAMIC_PUNCH, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_BULLET_PUNCH},
        {MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_CLOSE_COMBAT, MOVE_CRUNCH},
        {MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_MEGAHORN, MOVE_ICE_PUNCH},
        {MOVE_STONE_EDGE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE},
        {MOVE_BRAVE_BIRD, MOVE_RETURN, MOVE_U_TURN, MOVE_ROOST},
    },
};

#if IS_FRLG
#include "data/trainer_tower_star.h"
#endif

static s32 GetGymTowerOpponentIndex(void)
{
    s32 i;
    if (!IS_GYM_TOWER || sTrainerTowerOpponent == NULL)
        return -1;
    for (i = 0; i < ARRAY_COUNT(sGymTowerLeaders); i++)
    {
        if (StringCompare(sTrainerTowerOpponent->name,
                          sGymTowerLeaders[i].name) == 0)
            return i;
    }
    return -1;
}

void CallTrainerTowerFunc(void)
{
    SetUpTrainerTowerDataStruct();
    sTrainerTowerFunctions[gSpecialVar_0x8004]();
    FreeTrainerTowerDataStruct();
}

u8 GetTrainerTowerOpponentClass(void)
{
    if (sTrainerTowerOpponent->starFloor != NULL || GetGymTowerOpponentIndex() >= 0)
        return TRAINER_CLASS_LEADER_FRLG;
    return gFacilityClassToTrainerClass[sTrainerTowerOpponent->facilityClass];
}

void GetTrainerTowerOpponentName(u8 *dest, u8 opponentIdx)
{
#if IS_FRLG
    if (sTrainerTowerOpponent->starFloor != NULL && opponentIdx == 1)
    {
        StringCopy(dest, sTrainerTowerOpponent->starFloor->johtoName);
        return;
    }
#endif
    StringCopyN(dest, sTrainerTowerOpponent->name, 11);
}

u8 GetTrainerTowerTrainerFrontSpriteId(u8 opponentIdx)
{
    s32 gymIdx = GetGymTowerOpponentIndex();
#if IS_FRLG
    if (sTrainerTowerOpponent->starFloor != NULL)
        return opponentIdx == 1 ? sTrainerTowerOpponent->starFloor->johtoPic : sGymTowerLeaders[sTrainerTowerOpponent->floorIdx].pic;
#endif
    if (gymIdx >= 0)
        return sGymTowerLeaders[gymIdx].pic;
    return gFacilityClassToPicIndex[sTrainerTowerOpponent->facilityClass];
}

void InitTrainerTowerBattleStruct(void)
{
    u16 trainerId;
    int i;

    SetUpTrainerTowerDataStruct();
    sTrainerTowerOpponent = AllocZeroed(sizeof(*sTrainerTowerOpponent));
    trainerId = VarGet(VAR_TEMP_1);
#if IS_FRLG
    if (IS_STAR_TOWER)
    {
        trainerId = 0;
        sTrainerTowerOpponent->floorIdx = sTrainerTowerState->floorIdx;
        sTrainerTowerOpponent->starFloor = &sStarTowerFloors[sTrainerTowerOpponent->floorIdx];
        TRAINER_BATTLE_PARAM.opponentA = sTrainerTowerOpponent->starFloor->trainerIds[0];
        TRAINER_BATTLE_PARAM.opponentB = sTrainerTowerOpponent->starFloor->trainerIds[1];
    }
#endif
    if (sTrainerTowerOpponent->starFloor != NULL)
    {
        static const u8 sBlueName[] = _("BLUE");
        u8 floorIdx = sTrainerTowerOpponent->floorIdx;
        StringCopy(sTrainerTowerOpponent->name, floorIdx == MAX_TRAINER_TOWER_FLOORS - 1
                   ? sBlueName : sGymTowerLeaders[floorIdx].name);
    }
    else
    {
        StringCopyN(sTrainerTowerOpponent->name, CURR_FLOOR.trainers[trainerId].name, sizeof(sTrainerTowerOpponent->name));
    }

    for (i = 0; i < 6; i++)
    {
        sTrainerTowerOpponent->speechWin[i] = CURR_FLOOR.trainers[trainerId].speechWin[i];
        sTrainerTowerOpponent->speechLose[i] = CURR_FLOOR.trainers[trainerId].speechLose[i];

        if (CURR_FLOOR.challengeType == CHALLENGE_TYPE_DOUBLE)
        {
            sTrainerTowerOpponent->speechWin2[i] = CURR_FLOOR.trainers[trainerId + 1].speechWin[i];
            sTrainerTowerOpponent->speechLose2[i] = CURR_FLOOR.trainers[trainerId + 1].speechLose[i];
        }
    }

    sTrainerTowerOpponent->battleType = CURR_FLOOR.challengeType;
    sTrainerTowerOpponent->facilityClass = CURR_FLOOR.trainers[trainerId].facilityClass;
    sTrainerTowerOpponent->textColor = CURR_FLOOR.trainers[trainerId].textColor;
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    SetTrainerHillVBlankCounter(&TRAINER_TOWER.timer);
#endif //FREE_TRAINER_TOWER
    FreeTrainerTowerDataStruct();
}

void FreeTrainerTowerBattleStruct(void)
{
    FREE_AND_SET_NULL(sTrainerTowerOpponent);
}

void GetTrainerTowerOpponentWinText(u8 *dest, u8 opponentIdx)
{
    s32 gymIdx = GetGymTowerOpponentIndex();

    VarSet(VAR_TEMP_3, opponentIdx);
    TrainerTowerGetOpponentTextColor(sTrainerTowerOpponent->battleType, sTrainerTowerOpponent->facilityClass);
#if IS_FRLG
    if (sTrainerTowerOpponent->starFloor != NULL)
        StringCopy(dest, sTrainerTowerOpponent->starFloor->speeches[opponentIdx][TRAINER_TOWER_TEXT_PLAYER_LOST]);
    else
#endif
    if (gymIdx >= 0 && opponentIdx == 0)
        StringCopy(dest, sGymTowerSpeeches[gymIdx][TRAINER_TOWER_TEXT_PLAYER_LOST]);
    else if (opponentIdx == 0)
        TT_ConvertEasyChatMessageToString(sTrainerTowerOpponent->speechWin, dest);
    else
        TT_ConvertEasyChatMessageToString(sTrainerTowerOpponent->speechWin2, dest);
}

void GetTrainerTowerOpponentLoseText(u8 *dest, u8 opponentIdx)
{
    s32 gymIdx = GetGymTowerOpponentIndex();

    VarSet(VAR_TEMP_3, opponentIdx);
    TrainerTowerGetOpponentTextColor(sTrainerTowerOpponent->battleType, sTrainerTowerOpponent->facilityClass);
#if IS_FRLG
    if (sTrainerTowerOpponent->starFloor != NULL)
        StringCopy(dest, sTrainerTowerOpponent->starFloor->speeches[opponentIdx][TRAINER_TOWER_TEXT_PLAYER_WON]);
    else
#endif
    if (gymIdx >= 0 && opponentIdx == 0)
        StringCopy(dest, sGymTowerSpeeches[gymIdx][TRAINER_TOWER_TEXT_PLAYER_WON]);
    else if (opponentIdx == 0)
        TT_ConvertEasyChatMessageToString(sTrainerTowerOpponent->speechLose, dest);
    else
        TT_ConvertEasyChatMessageToString(sTrainerTowerOpponent->speechLose2, dest);
}

static void SetUpTrainerTowerDataStruct(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    u32 challengeType = TOWER_LAYOUT_CHALLENGE;
#else
    u32 challengeType = CHALLENGE_TYPE_SINGLE;
#endif // FREE_TRAINER_TOWER
    s32 i;
    const struct TrainerTowerFloor *const * floors_p;

    sTrainerTowerState = AllocZeroed(sizeof(*sTrainerTowerState));
    sTrainerTowerState->floorIdx = gMapHeader.mapLayoutId - LAYOUT_TRAINER_TOWER_1F;
    // if (ReadTrainerTowerAndValidate() == TRUE)
    //     CEReaderTool_LoadTrainerTower(&sTrainerTowerState->data);
    // else
    // {
        struct TrainerTowerState * ttstate_p = sTrainerTowerState;
        const struct EReaderTrainerTowerSetSubstruct * header_p = &gTrainerTowerLocalHeader;
        memcpy(&ttstate_p->data, header_p, sizeof(struct EReaderTrainerTowerSetSubstruct));
        floors_p = gTrainerTowerFloors[challengeType];
        for (i = 0; i < MAX_TRAINER_TOWER_FLOORS; i++)
        {
            *(sTrainerTowerState->data.floors + i) = *(floors_p[i]); // manual pointer arithmetic needed to match
        }
        sTrainerTowerState->data.checksum = CalcByteArraySum((void *)sTrainerTowerState->data.floors, sizeof(sTrainerTowerState->data.floors));

        if (IS_GYM_TOWER)
        {
            sTrainerTowerState->data.id = GYM_TOWER_RECORD_ID;
            for (i = 0; i < MAX_TRAINER_TOWER_FLOORS; i++)
            {
                sTrainerTowerState->data.floors[i].challengeType = CHALLENGE_TYPE_SINGLE;
                StringCopy(sTrainerTowerState->data.floors[i].trainers[0].name,
                           sGymTowerLeaders[i].name);
            }
        }
        ValidateOrResetCurTrainerTowerRecord();
    // }
}

static void FreeTrainerTowerDataStruct(void)
{
    TRY_FREE_AND_SET_NULL(sTrainerTowerState);
}

static void InitTrainerTowerFloor(void)
{
    if (gMapHeader.mapLayoutId - LAYOUT_TRAINER_TOWER_LOBBY > sTrainerTowerState->data.numFloors)
    {
        gSpecialVar_Result = 3; // Skip past usable challenge types
        SetCurrentMapLayout(LAYOUT_TRAINER_TOWER_ROOF);
    }
    else
    {
        gSpecialVar_Result = CURR_FLOOR.challengeType;
        SetCurrentMapLayout(sFloorLayouts[sTrainerTowerState->floorIdx][gSpecialVar_Result]);
        SetTrainerTowerNPCGraphics();
    }
}

static void SetTrainerTowerNPCGraphics(void)
{
    s32 i, j;
    u16 trainerGfx1, trainerGfx2, facilityClass;
#if IS_FRLG
    if (IS_STAR_TOWER)
    {
        u8 floor = sTrainerTowerState->floorIdx;
        VarSet(VAR_OBJ_GFX_ID_0, sGymTowerLeaders[floor].gfx);
        VarSet(VAR_OBJ_GFX_ID_3, sStarTowerFloors[floor].johtoGfx);
        return;
    }
#endif
    if (IS_GYM_TOWER && sTrainerTowerState->floorIdx < ARRAY_COUNT(sGymTowerLeaders))
    {
        VarSet(VAR_OBJ_GFX_ID_1,
               sGymTowerLeaders[sTrainerTowerState->floorIdx].gfx);
        return;
    }

    switch (CURR_FLOOR.challengeType)
    {
    case CHALLENGE_TYPE_SINGLE:
        facilityClass = CURR_FLOOR.trainers[0].facilityClass;
        for (i = 0; i < NELEMS(sSingleBattleTrainerInfo); i++)
        {
            if (sSingleBattleTrainerInfo[i].facilityClass == facilityClass)
                break;
        }

        if (i != NELEMS(sSingleBattleTrainerInfo))
            trainerGfx1 = sSingleBattleTrainerInfo[i].objGfx;
        else
            trainerGfx1 = OBJ_EVENT_GFX_YOUNGSTER_FRLG;

        VarSet(VAR_OBJ_GFX_ID_1, trainerGfx1);
        break;
    case CHALLENGE_TYPE_DOUBLE:
        facilityClass = CURR_FLOOR.trainers[0].facilityClass;
        for (i = 0; i < NELEMS(sDoubleBattleTrainerInfo); i++)
        {
            if (sDoubleBattleTrainerInfo[i].facilityClass == facilityClass)
                break;
        }
        if (i != NELEMS(sDoubleBattleTrainerInfo))
        {
            trainerGfx1  = sDoubleBattleTrainerInfo[i].objGfx1;
            trainerGfx2 = sDoubleBattleTrainerInfo[i].objGfx2;
        }
        else
        {
            trainerGfx1  = OBJ_EVENT_GFX_YOUNGSTER_FRLG;
            trainerGfx2 = OBJ_EVENT_GFX_YOUNGSTER_FRLG;
        }
        VarSet(VAR_OBJ_GFX_ID_0, trainerGfx1);
        VarSet(VAR_OBJ_GFX_ID_3, trainerGfx2);
        break;
    case CHALLENGE_TYPE_KNOCKOUT:
        for (j = 0; j < MAX_TRAINERS_PER_FLOOR; j++)
        {
            facilityClass = CURR_FLOOR.trainers[j].facilityClass;
            for (i = 0; i < NELEMS(sSingleBattleTrainerInfo); i++)
            {
                if (sSingleBattleTrainerInfo[i].facilityClass == facilityClass)
                    break;
            }

            if (i != NELEMS(sSingleBattleTrainerInfo))
                trainerGfx1 = sSingleBattleTrainerInfo[i].objGfx;
            else
                trainerGfx1 = OBJ_EVENT_GFX_YOUNGSTER;

            switch (j)
            {
            case 0:
                VarSet(VAR_OBJ_GFX_ID_2, trainerGfx1);
                break;
            case 1:
                VarSet(VAR_OBJ_GFX_ID_0, trainerGfx1);
                break;
            case 2:
                VarSet(VAR_OBJ_GFX_ID_1, trainerGfx1);
                break;
            }
        }
    }
}

static void TT_ConvertEasyChatMessageToString(u16 *ecWords, u8 *dest)
{
    s32 i;
    ConvertEasyChatWordsToString(dest, ecWords, 3, 2);
    if ((unsigned)GetStringWidth(FONT_NORMAL, dest, -1) > 196)
    {
        // Has to be printed 2x3
        ConvertEasyChatWordsToString(dest, ecWords, 2, 3);
        // Skip line 1
        i = 0;
        while (dest[i++] != CHAR_NEWLINE)
            ;
        // Skip line 2
        while (dest[i] != CHAR_NEWLINE)
            i++;
        // Replace \n with \l at the end of line 2
        dest[i] = CHAR_PROMPT_SCROLL;
    }
}

static void BufferTowerOpponentSpeech(void)
{
    u16 trainerId = gSpecialVar_0x8006;
    u8 facilityClass;
    u8 challengeType = CURR_FLOOR.challengeType;

    if (challengeType != CHALLENGE_TYPE_DOUBLE)
        facilityClass = CURR_FLOOR.trainers[trainerId].facilityClass;
    else
        facilityClass = CURR_FLOOR.trainers[0].facilityClass;

#if IS_FRLG
    if (IS_STAR_TOWER && trainerId < 2
     && gSpecialVar_0x8005 >= TRAINER_TOWER_TEXT_INTRO
     && gSpecialVar_0x8005 <= TRAINER_TOWER_TEXT_AFTER)
    {
        const struct StarTowerFloor *floor = &sStarTowerFloors[sTrainerTowerState->floorIdx];
        if (gSpecialVar_0x8005 != TRAINER_TOWER_TEXT_AFTER)
            TrainerTowerGetOpponentTextColor(challengeType, facilityClass);
        StringCopy(gStringVar4, floor->speeches[trainerId][gSpecialVar_0x8005]);
        return;
    }
#endif

    if (IS_GYM_TOWER && trainerId == 0
     && sTrainerTowerState->floorIdx < ARRAY_COUNT(sGymTowerSpeeches)
     && gSpecialVar_0x8005 >= TRAINER_TOWER_TEXT_INTRO
     && gSpecialVar_0x8005 <= TRAINER_TOWER_TEXT_AFTER)
    {
        if (gSpecialVar_0x8005 != TRAINER_TOWER_TEXT_AFTER)
            TrainerTowerGetOpponentTextColor(challengeType, facilityClass);
        StringCopy(gStringVar4, sGymTowerSpeeches[sTrainerTowerState->floorIdx][gSpecialVar_0x8005]);
        return;
    }

    switch (gSpecialVar_0x8005)
    {
    case TRAINER_TOWER_TEXT_INTRO:
        TrainerTowerGetOpponentTextColor(challengeType, facilityClass);
        TT_ConvertEasyChatMessageToString(CURR_FLOOR.trainers[trainerId].speechBefore, gStringVar4);
        break;
    case TRAINER_TOWER_TEXT_PLAYER_LOST:
        TrainerTowerGetOpponentTextColor(challengeType, facilityClass);
        TT_ConvertEasyChatMessageToString(CURR_FLOOR.trainers[trainerId].speechWin, gStringVar4);
        break;
    case TRAINER_TOWER_TEXT_PLAYER_WON:
        TrainerTowerGetOpponentTextColor(challengeType, facilityClass);
        TT_ConvertEasyChatMessageToString(CURR_FLOOR.trainers[trainerId].speechLose, gStringVar4);
        break;
    case TRAINER_TOWER_TEXT_AFTER:
        TT_ConvertEasyChatMessageToString(CURR_FLOOR.trainers[trainerId].speechAfter, gStringVar4);
        break;
    }
}

static void TrainerTowerGetOpponentTextColor(u8 challengeType, u8 facilityClass)
{
    // u16 gender = MALE;
    // int i;
    // switch (challengeType)
    // {
    // case CHALLENGE_TYPE_SINGLE:
    // case CHALLENGE_TYPE_KNOCKOUT:
    //     for (i = 0; i < NELEMS(sSingleBattleTrainerInfo); i++)
    //     {
    //         if (sSingleBattleTrainerInfo[i].facilityClass == facilityClass)
    //             break;
    //     }
    //     if (i != NELEMS(sSingleBattleTrainerInfo))
    //         gender = sSingleBattleTrainerInfo[i].gender;
    //     break;
    // case CHALLENGE_TYPE_DOUBLE:
    //     for (i = 0; i < NELEMS(sDoubleBattleTrainerInfo); i++)
    //     {
    //         if (sDoubleBattleTrainerInfo[i].facilityClass == facilityClass)
    //             break;
    //     }
    //     if (i != NELEMS(sDoubleBattleTrainerInfo))
    //     {
    //         if (VarGet(VAR_TEMP_3))
    //             gender = sDoubleBattleTrainerInfo[i].gender2;
    //         else
    //             gender = sDoubleBattleTrainerInfo[i].gender1;
    //     }
    //     break;
    // }
    // gSpecialVar_PrevTextColor = gSpecialVar_TextColor;
    // gSpecialVar_TextColor = gender;
}

static void CB2_EndTrainerTowerBattle(void)
{
    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

static void Task_DoTrainerTowerBattle(u8 taskId)
{
    if (IsBattleTransitionDone() == TRUE)
    {
        gMain.savedCallback = CB2_EndTrainerTowerBattle;
        CleanupOverworldWindowsAndTilemaps();
        SetMainCallback2(CB2_InitBattle);
        DestroyTask(taskId);
    }
}

static void DoTrainerTowerBattle(void)
{
    gBattleTypeFlags = BATTLE_TYPE_TRAINER | BATTLE_TYPE_TRAINER_TOWER;

    if (CURR_FLOOR.challengeType == CHALLENGE_TYPE_DOUBLE)
        gBattleTypeFlags |= BATTLE_TYPE_DOUBLE;

    InitTrainerBattleParameter();
    gIsDebugBattle = FALSE;
#if IS_FRLG
    if (IS_STAR_TOWER)
    {
        const struct StarTowerFloor *floor = &sStarTowerFloors[sTrainerTowerState->floorIdx];
        gBattleTypeFlags |= BATTLE_TYPE_TWO_OPPONENTS;
        TRAINER_BATTLE_PARAM.opponentA = floor->trainerIds[0];
        TRAINER_BATTLE_PARAM.opponentB = floor->trainerIds[1];
    }
#endif
    BuildEnemyParty();
    CreateTask(Task_DoTrainerTowerBattle, 1);
    PlayMapChosenOrBattleBGM(0);
    BattleTransition_StartOnField(GetSpecialBattleTransition(B_TRANSITION_GROUP_TRAINER_HILL));
}

static void TrainerTowerGetChallengeType(void)
{
    if (!gSpecialVar_0x8005)
        gSpecialVar_Result = CURR_FLOOR.challengeType;
}

static void TrainerTowerAddFloorCleared(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    TRAINER_TOWER.floorsCleared++;
#endif //FREE_TRAINER_TOWER
}

// So the player can safely go back through defeated floors to use the Poke Center (or exit challenge)
static void GetFloorAlreadyCleared(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    u16 mapLayoutId = gMapHeader.mapLayoutId;
    if (mapLayoutId - LAYOUT_TRAINER_TOWER_1F == TRAINER_TOWER.floorsCleared
     && mapLayoutId - LAYOUT_TRAINER_TOWER_LOBBY <= CURR_FLOOR.floorIdx)
        gSpecialVar_Result = FALSE;
    else
        gSpecialVar_Result = TRUE;
#else
    gSpecialVar_Result = TRUE;
#endif //FREE_TRAINER_TOWER
}

static void StartTrainerTowerChallenge(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    gSaveBlock1Ptr->towerChallengeId = gSpecialVar_0x8005;
    if (!IS_STAR_TOWER && gSaveBlock1Ptr->towerChallengeId >= NUM_TOWER_CHALLENGE_TYPES)
        gSaveBlock1Ptr->towerChallengeId = CHALLENGE_TYPE_SINGLE;

    // Gym uses Single maps and the existing save slot.
    sTrainerTowerState->data.id = (gSpecialVar_0x8005 == CHALLENGE_MENU_GYM)
        ? GYM_TOWER_RECORD_ID : gTrainerTowerLocalHeader.id;
    ValidateOrResetCurTrainerTowerRecord();
    TRAINER_TOWER.validated = TRUE;
    TRAINER_TOWER.floorsCleared = 0;
    SetTrainerHillVBlankCounter(&TRAINER_TOWER.timer);
    TRAINER_TOWER.timer = 0;
    TRAINER_TOWER.spokeToOwner = FALSE;
    TRAINER_TOWER.checkedFinalTime = FALSE;
#endif //FREE_TRAINER_TOWER
}

#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
// Time is stored as frames plus one. The marker identifies the record in older saves.
#define STAR_TOWER_TIME_MASK ((1u << 18) - 1)
#define STAR_TOWER_PRIZE_BIT (1u << 18)
#define STAR_TOWER_RECORD_MARKER 0x3A580000
STATIC_ASSERT(TRAINER_TOWER_MAX_TIME + 1 <= STAR_TOWER_TIME_MASK, StarTowerTimeFitsRecord);

static u32 GetStarTowerRecord(void)
{
    u32 record = GetGameStat(GAME_STAT_STAR_TOWER_RECORD);
    if ((record & ~(STAR_TOWER_TIME_MASK | STAR_TOWER_PRIZE_BIT)) != STAR_TOWER_RECORD_MARKER)
        return 0;
    return record & (STAR_TOWER_TIME_MASK | STAR_TOWER_PRIZE_BIT);
}

static bool32 HasTowerPrize(void)
{
    if (IS_STAR_TOWER)
        return (GetStarTowerRecord() & STAR_TOWER_PRIZE_BIT) != 0;
    return TRAINER_TOWER.receivedPrize;
}
#endif

u32 GetStarTowerBestTime(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    u32 time = GetStarTowerRecord() & STAR_TOWER_TIME_MASK;
    if (time != 0)
        return time - 1;
#endif
    return TRAINER_TOWER_MAX_TIME;
}

static void GetOwnerState(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    ClearTrainerHillVBlankCounter();
    gSpecialVar_Result = 0;

    if (TRAINER_TOWER.spokeToOwner)
        gSpecialVar_Result++;
    if (HasTowerPrize() && TRAINER_TOWER.checkedFinalTime)
        gSpecialVar_Result++;

    TRAINER_TOWER.spokeToOwner = TRUE;
#else
    gSpecialVar_Result = 2;
#endif //FREE_TRAINER_TOWER
}

static void GiveChallengePrize(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    u16 itemId = sPrizeList[sTrainerTowerState->data.floors->prize];

    if (HasTowerPrize())
    {
        gSpecialVar_Result = 2;
    }
    else if (AddBagItem(itemId, 1) == TRUE)
    {
        CopyItemName(itemId, gStringVar2);
        if (IS_STAR_TOWER)
            SetGameStat(GAME_STAT_STAR_TOWER_RECORD, STAR_TOWER_RECORD_MARKER | GetStarTowerRecord() | STAR_TOWER_PRIZE_BIT);
        else
            TRAINER_TOWER.receivedPrize = TRUE;
        gSpecialVar_Result = 0;
    }
    else
    {
        gSpecialVar_Result = 1;
    }
#else
    gSpecialVar_Result = 0;
#endif //FREE_TRAINER_TOWER
}

static void CheckFinalTime(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    u32 bestTime = IS_STAR_TOWER ? GetStarTowerBestTime() : GetTrainerTowerRecordTime(&TRAINER_TOWER.bestTime);

    if (TRAINER_TOWER.checkedFinalTime)
    {
        gSpecialVar_Result = 2;
    }
    else if (bestTime > TRAINER_TOWER.timer)
    {
        if (IS_STAR_TOWER)
            SetGameStat(GAME_STAT_STAR_TOWER_RECORD, STAR_TOWER_RECORD_MARKER | (GetStarTowerRecord() & STAR_TOWER_PRIZE_BIT) | (TRAINER_TOWER.timer + 1));
        else
            SetTrainerTowerRecordTime(&TRAINER_TOWER.bestTime, TRAINER_TOWER.timer);
        gSpecialVar_Result = 0;
    }
    else
    {
        gSpecialVar_Result = 1;
    }

    TRAINER_TOWER.checkedFinalTime = TRUE;
    CardExtras_CaptureTowerTime();
#else
    gSpecialVar_Result = 0;
#endif //FREE_TRAINER_TOWER
}

static void TrainerTowerResumeTimer(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    if (!TRAINER_TOWER.spokeToOwner)
    {
        if (TRAINER_TOWER.timer >= TRAINER_TOWER_MAX_TIME)
            TRAINER_TOWER.timer = TRAINER_TOWER_MAX_TIME;
        else
            SetTrainerHillVBlankCounter(&TRAINER_TOWER.timer);
    }
#endif //FREE_TRAINER_TOWER
}

static void TrainerTowerSetPlayerLost(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    TRAINER_TOWER.hasLost = TRUE;
#endif //FREE_TRAINER_TOWER
}

static void GetTrainerTowerChallengeStatus(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    if (TRAINER_TOWER.hasLost)
    {
        TRAINER_TOWER.hasLost = FALSE;
        gSpecialVar_Result = TT_CHALLENGE_STATUS_LOST;
    }
    else if (TRAINER_TOWER.unkA_4)
    {
        TRAINER_TOWER.unkA_4 = FALSE;
        gSpecialVar_Result = TT_CHALLENGE_STATUS_UNK;
    }
    else
    {
        gSpecialVar_Result = TT_CHALLENGE_STATUS_NORMAL;
    }
#else
    gSpecialVar_Result = TT_CHALLENGE_STATUS_NORMAL;
#endif //FREE_TRAINER_TOWER
}

#define PRINT_TOWER_TIME(src) ({                                                           \
    s32 minutes, seconds, centiseconds, frames;                                            \
                                                                                           \
    frames = (src);                                                                        \
                                                                                           \
    minutes = frames / (60 * 60);                                                          \
    frames %= (60 * 60);                                                                   \
    seconds = frames / 60;                                                                 \
    frames %= 60;                                                                          \
    centiseconds = frames * 168 / 100;                                                     \
                                                                                           \
    ConvertIntToDecimalStringN(gStringVar1, minutes, STR_CONV_MODE_RIGHT_ALIGN, 2);        \
    ConvertIntToDecimalStringN(gStringVar2, seconds, STR_CONV_MODE_RIGHT_ALIGN, 2);        \
    ConvertIntToDecimalStringN(gStringVar3, centiseconds, STR_CONV_MODE_LEADING_ZEROS, 2); \
})

static void GetCurrentTime(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    if (TRAINER_TOWER.timer >= TRAINER_TOWER_MAX_TIME)
    {
        ClearTrainerHillVBlankCounter();
        TRAINER_TOWER.timer = TRAINER_TOWER_MAX_TIME;
    }

    PRINT_TOWER_TIME(TRAINER_TOWER.timer);
#else
    ConvertIntToDecimalStringN(gStringVar1, 0, STR_CONV_MODE_RIGHT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar2, 0, STR_CONV_MODE_RIGHT_ALIGN, 2);
    ConvertIntToDecimalStringN(gStringVar3, 0, STR_CONV_MODE_LEADING_ZEROS, 2);
#endif //FREE_TRAINER_TOWER
}

static void ShowResultsBoard(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    u8 windowId;
    s32 i;

    ValidateOrResetCurTrainerTowerRecord();
    windowId = AddWindow(sTimeBoardWindowTemplate);
    LoadMessageBoxAndBorderGfx();
    DrawStdWindowFrame(windowId, FALSE);
    AddTextPrinterParameterized(windowId, FONT_NORMAL, gText_TimeBoard, 74, 0, TEXT_SKIP_DRAW, NULL);

    for (i = 0; i < NUM_TOWER_CHALLENGE_TYPES; i++)
    {
        PRINT_TOWER_TIME(GetTrainerTowerRecordTime(&TRAINER_TOWER.bestTime));

        StringExpandPlaceholders(gStringVar4, gText_XMinYZSec);
        AddTextPrinterParameterized(windowId, FONT_NORMAL, gTrainerTowerChallengeTypeTexts[i - 1], 24, 36 + 20 * i, TEXT_SKIP_DRAW, NULL);
        AddTextPrinterParameterized(windowId, FONT_NORMAL, gStringVar4, 96, 46 + 20 * i, TEXT_SKIP_DRAW, NULL);
    }

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
    VarSet(VAR_TEMP_1, windowId);
#endif //FREE_TRAINER_TOWER
}

static void CloseResultsBoard(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    u8 windowId = VarGet(VAR_TEMP_1);
    ClearStdWindowAndFrameToTransparent(windowId, TRUE);
    RemoveWindow(windowId);
#endif //FREE_TRAINER_TOWER
}

static void TrainerTowerGetDoublesEligiblity(void)
{
    gSpecialVar_Result = GetMonsStateToDoubles();
}


static void TrainerTowerGetNumFloors(void)
{
    if (sTrainerTowerState->data.numFloors != sTrainerTowerState->data.floors[0].floorIdx)
    {
        ConvertIntToDecimalStringN(gStringVar1, sTrainerTowerState->data.numFloors, STR_CONV_MODE_LEFT_ALIGN, 1);
        gSpecialVar_Result = TRUE;
    }
    else
    {
        gSpecialVar_Result = FALSE;
    }
}

// Dummied? equivalent to gSpecialVar_Result = FALSE
// If it were to return TRUE the player would be warped back to the lobby
static void ShouldWarpToCounter(void)
{
    if (gMapHeader.mapLayoutId == LAYOUT_TRAINER_TOWER_LOBBY && VarGet(VAR_MAP_SCENE_TRAINER_TOWER) == 0)
        gSpecialVar_Result = FALSE;
    else
        gSpecialVar_Result = FALSE;
}

static void PlayTrainerTowerEncounterMusic(void)
{
    s32 i;
    u16 idx = VarGet(VAR_TEMP_1);
    u8 facilityClass = CURR_FLOOR.trainers[idx].facilityClass;

    for (i = 0; i < ARRAY_COUNT(sTrainerEncounterMusicLUT); i++)
    {
        if (sTrainerEncounterMusicLUT[i].facilityClass == gFacilityClassToTrainerClass[facilityClass])
            break;
    }

    if (i != ARRAY_COUNT(sTrainerEncounterMusicLUT))
    {
        idx = sTrainerEncounterMusicLUT[i].musicId;
    }
    else
    {
        idx = 0;
    }
    PlayNewMapMusic(sTrainerTowerEncounterMusic[idx]);
}

static void HasSpokenToOwner(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    gSpecialVar_Result = TRAINER_TOWER.spokeToOwner;
#endif //FREE_TRAINER_TOWER
}

static void BuildEnemyParty(void)
{
    u16 trainerIdx = VarGet(VAR_TEMP_1);
    s32 level = GetPartyMaxLevel();
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    u8 floorIdx = TRAINER_TOWER.floorsCleared;
#else
    u8 floorIdx = gMapHeader.mapLayoutId - LAYOUT_TRAINER_TOWER_1F;
#endif //FREE_TRAINER_TOWER
    s32 i;
    u8 monIdx;

    ZeroEnemyPartyMons();
#if IS_FRLG
    if (IS_STAR_TOWER)
    {
        u8 floorIdx = sTrainerTowerState->floorIdx;
        const struct StarTowerFloor *floor = &sStarTowerFloors[floorIdx];

        for (i = 0; i < PARTY_SIZE / 2; i++)
        {
            u8 kantoIdx = floor->kantoParty[i];
            struct Pokemon *kantoMon = &gParties[B_TRAINER_OPPONENT_A][i];
            struct Pokemon *johtoMon = &gParties[B_TRAINER_OPPONENT_B][i];
            u32 moveSlot;

            CreateMon(kantoMon, sGymTowerLeaders[floorIdx].species[kantoIdx], level, 0, (struct OriginalTrainerId){0});
            CreateMon(johtoMon, floor->johtoParty[i].species, level, 0, (struct OriginalTrainerId){0});
            for (moveSlot = 0; moveSlot < MAX_MON_MOVES; moveSlot++)
            {
                SetMonMoveSlot(kantoMon, sGymTowerMoves[floorIdx][kantoIdx][moveSlot], moveSlot);
                SetMonMoveSlot(johtoMon, floor->johtoParty[i].moves[moveSlot], moveSlot);
            }
            CalculateMonStats(kantoMon);
            CalculateMonStats(johtoMon);
            u16 kantoHP = GetMonData(kantoMon, MON_DATA_MAX_HP);
            u16 johtoHP = GetMonData(johtoMon, MON_DATA_MAX_HP);
            SetMonData(kantoMon, MON_DATA_HP, &kantoHP);
            SetMonData(johtoMon, MON_DATA_HP, &johtoHP);
        }
        return;
    }
#endif

    if (IS_GYM_TOWER && sTrainerTowerState->floorIdx < ARRAY_COUNT(sGymTowerLeaders))
    {
        for (i = 0; i < PARTY_SIZE; i++)
        {
            CreateMon(&gParties[B_TRAINER_OPPONENT_A][i],
                      sGymTowerLeaders[sTrainerTowerState->floorIdx].species[i],
                      level, 0, (struct OriginalTrainerId){0});
            {
                u32 moveSlot;
                u8 pp = 10;
                u8 ppBonuses = 0;
                SetMonData(&gParties[B_TRAINER_OPPONENT_A][i],
                           MON_DATA_PP_BONUSES, &ppBonuses);
                for (moveSlot = 0; moveSlot < 4; moveSlot++)
                {
                    u16 move = sGymTowerMoves[sTrainerTowerState->floorIdx][i][moveSlot];
                    SetMonData(&gParties[B_TRAINER_OPPONENT_A][i],
                               MON_DATA_MOVE1 + moveSlot, &move);
                    SetMonData(&gParties[B_TRAINER_OPPONENT_A][i],
                               MON_DATA_PP1 + moveSlot, &pp);
                }
            }
            CalculateMonStats(&gParties[B_TRAINER_OPPONENT_A][i]);
            {
                u16 fullHP = GetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_MAX_HP);
                SetMonData(&gParties[B_TRAINER_OPPONENT_A][i], MON_DATA_HP, &fullHP);
            }
        }
        return;
    }


    switch (CURR_FLOOR.challengeType)
    {
    case CHALLENGE_TYPE_SINGLE:
    default:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            monIdx = i;
            CURR_FLOOR.trainers[trainerIdx].mons[monIdx].level = level;
            CreateBattleTowerMon(&gParties[B_TRAINER_OPPONENT_A][i], &CURR_FLOOR.trainers[trainerIdx].mons[monIdx]);
        }
        break;
    case CHALLENGE_TYPE_DOUBLE:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            trainerIdx = i % 2;
            monIdx = (sDoubleBattleChallengeMonIdxs[floorIdx][trainerIdx]
                      + i / 2) % PARTY_SIZE;
            CURR_FLOOR.trainers[trainerIdx].mons[monIdx].level = level;
            CreateBattleTowerMon(&gParties[B_TRAINER_OPPONENT_A][i], &CURR_FLOOR.trainers[trainerIdx].mons[monIdx]);
        }
        break;
    case CHALLENGE_TYPE_KNOCKOUT:
        for (i = 0; i < PARTY_SIZE; i++)
        {
            monIdx = (sKnockoutChallengeMonIdxs[floorIdx][trainerIdx]
                      + i) % PARTY_SIZE;
            CURR_FLOOR.trainers[trainerIdx].mons[monIdx].level = level;
            CreateBattleTowerMon(&gParties[B_TRAINER_OPPONENT_A][i], &CURR_FLOOR.trainers[trainerIdx].mons[monIdx]);
        }
        break;
    }
}

static s32 GetPartyMaxLevel(void)
{
    s32 topLevel = 0;
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES, NULL) != 0 && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG)
        {
            s32 currLevel = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_LEVEL, NULL);
            if (currLevel > topLevel)
                topLevel = currLevel;
        }
    }

    return topLevel;
}

static void ValidateOrResetCurTrainerTowerRecord(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    CardExtras_CaptureTowerTime();
    if (!IS_STAR_TOWER && TRAINER_TOWER.unk9 != sTrainerTowerState->data.id)
    {
        TRAINER_TOWER.unk9 = sTrainerTowerState->data.id;
        SetTrainerTowerRecordTime(&TRAINER_TOWER.bestTime, TRAINER_TOWER_MAX_TIME);
        TRAINER_TOWER.receivedPrize = FALSE;
    }
#endif //FREE_TRAINER_TOWER
}

void PrintTrainerTowerRecords(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    s32 i;
    u8 windowId = 0;

    SetUpTrainerTowerDataStruct();
    FillWindowPixelRect(0, PIXEL_FILL(0), 0, 0, 216, 144);
    ValidateOrResetCurTrainerTowerRecord();
    AddTextPrinterParameterized3(0, FONT_NORMAL, 0x4a, 0, sTextColors, 0, gText_TimeBoard);

    for (i = 0; i < NUM_TOWER_CHALLENGE_TYPES; i++)
    {
        PRINT_TOWER_TIME(GetTrainerTowerRecordTime(&gSaveBlock1Ptr->trainerTower[i].bestTime));
        StringExpandPlaceholders(gStringVar4, gText_XMinYZSec);
        AddTextPrinterParameterized3(windowId, FONT_NORMAL, 0x18, 0x24 + 0x14 * i, sTextColors, 0, gTrainerTowerChallengeTypeTexts[i]);
        AddTextPrinterParameterized3(windowId, FONT_NORMAL, 0x60, 0x24 + 0x14 * i, sTextColors, 0, gStringVar4);
    }

    PRINT_TOWER_TIME(CardExtras_GetGymTowerTime());
    StringExpandPlaceholders(gStringVar4, gText_XMinYZSec);
    AddTextPrinterParameterized3(windowId, FONT_NORMAL, 0x18, 0x24 + 0x14 * i, sTextColors, 0, COMPOUND_STRING("GYM BATTLE"));
    AddTextPrinterParameterized3(windowId, FONT_NORMAL, 0x68, 0x24 + 0x14 * i, sTextColors, 0, gStringVar4);

    PutWindowTilemap(windowId);
    CopyWindowToVram(windowId, COPYWIN_FULL);
    FreeTrainerTowerDataStruct();
#endif //FREE_TRAINER_TOWER
}

#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
static u32 GetTrainerTowerRecordTime(u32 *counter)
{
    return *counter;
}

static void SetTrainerTowerRecordTime(u32 *counter, u32 value)
{
    *counter = value;
}
#endif //FREE_TRAINER_TOWER

void ResetTrainerTowerResults(void)
{
#if FREE_TRAINER_TOWER == FALSE && IS_FRLG
    s32 i;

    for (i = 0; i < NUM_TOWER_CHALLENGE_TYPES; i++)
    {
        SetTrainerTowerRecordTime(&gSaveBlock1Ptr->trainerTower[i].bestTime, TRAINER_TOWER_MAX_TIME);
    }
#endif //FREE_TRAINER_TOWER
}
