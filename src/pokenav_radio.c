// Radio UI/programs adapted from Pokemon Heart & Soul Expansion.
// Donor commit: 167aa6d537b109bb229c231ddce4616974c4da71
#include "global.h"
#include "constants/buena_password.h"
#if IS_FRLG
#include "event_data.h"
#include "pokenav.h"
#include "window.h"
#include "bg.h"
#include "menu.h"
#include "sound.h"
#include "palette.h"
#include "decompress.h"
#include "dma3.h"
#include "gpu_regs.h"
#include "sprite.h"
#include "text.h"
#include "string_util.h"
#include "text_window.h"
#include "random.h"
#include "rtc.h"
#include "pokemon.h"
#include "item.h"
#include "move.h"
#include "script_menu.h"
#include "strings.h"
#include "wild_encounter.h"
#include "constants/layouts.h"
#include "kanto_swarm.h"
#include "overworld.h"
#include "region_map.h"
#include "event_data.h"
#include "data.h"
#include "pokedex.h"
#include "constants/pokedex.h"
#include "constants/songs.h"
#include "constants/region_map_sections.h"
#include "constants/maps.h"
#include "regions.h"
#include "constants/trainers.h"

#define RADIO_FRAME_BASE_TILE 150
#define RADIO_FRAME_PALETTE 4
#define RADIO_TEXT_PALETTE 5
#include "data/text/radio_strings.h"

#define GFXTAG_RADIO_DIAL 11
#define PALTAG_RADIO_DIAL 21

#define RADIO_TUNING_MIN 0
#define RADIO_TUNING_MAX 63
#define RADIO_TUNING_STEP 1
#define RADIO_DIAL_BASE_X 144
#define RADIO_DIAL_Y 28
#define RADIO_LINE_HEIGHT 16
#define RADIO_SCROLL_DELAY 90

#define MAX_RADIO_LINES 15
#define RADIO_LINE_BUF_SIZE 64
#define NUM_RADIO_LINE_BUFS 8

enum RadioStation
{
    RADIO_STATION_NONE,
    RADIO_STATION_POKEMON_TALK,
    RADIO_STATION_POKEDEX_SHOW,
    RADIO_STATION_POKEMON_MUSIC,
    RADIO_STATION_LUCKY_CHANNEL,
    RADIO_STATION_BUENAS_PASSWORD,
    RADIO_STATION_UNOWN,
    RADIO_STATION_PLACES_AND_PEOPLE,
    RADIO_STATION_LETS_ALL_SING,
    RADIO_STATION_POKE_FLUTE,
    RADIO_STATION_EVOLUTION,
    RADIO_STATION_HOENN_BROADCAST,
    RADIO_STATION_HOENN_SOUND,
    RADIO_STATION_ROCKET_FIVE_ISLAND,
    RADIO_STATION_JOHTO_SOUND,
    NUM_RADIO_STATIONS,
};

struct RadioChannelEntry
{
    s32 tuningPos;
    u8 station;
    const u8 *name;
};

#define OPT_SEGMENTS_PER_CYCLE 5
#define OPT_INTERLUDE_DELAY (RADIO_SCROLL_DELAY * 4)

enum OPT_Phase
{
    OPT_PHASE_INTRO,
    OPT_PHASE_POKEMON,
    OPT_PHASE_INTERLUDE,
    OPT_PHASE_REPORT,
};

struct Pokenav_Radio
{
    u32 (*callback)(void);
    s32 tuningPos;
    u8 tuneDelay;
    u8 currentStation;
    u16 scrollTimer;
    u8 currentLine;
    u8 numLines;
    bool8 needsScroll;
    u8 optSegmentCounter;
    u8 optPhase;
    u16 currentMusic;
    u32 buenaBroadcastDay;
    u32 pokemonMusicDay;
    u8 pokemonMusicDayTimer;
    const u8 *lines[MAX_RADIO_LINES];
    u8 lineBuffers[NUM_RADIO_LINE_BUFS][RADIO_LINE_BUF_SIZE];
};

struct Pokenav_RadioGfx
{
    bool32 (*isTaskActiveCB)(void);
    u32 loopedTaskId;
    struct Sprite *dialSprite;
    u16 stationNameWindowId;
    u16 radioTextWindowId;
    u16 bgTilemapBuffer1[BG_SCREEN_SIZE / 2];
    u16 bgTilemapBuffer2[BG_SCREEN_SIZE / 2];
};

enum
{
    POKENAV_RADIO_FUNC_NONE,
    POKENAV_RADIO_FUNC_TUNE,
    POKENAV_RADIO_FUNC_EXIT,
    POKENAV_RADIO_FUNC_SCROLL,
};

static u32 HandleRadioInput(void);
static u32 GetExitRadioMenuId(void);
static u32 LoopedTask_OpenRadio(s32 state);
static u32 LoopedTask_TuneRadio(s32 state);
static u32 LoopedTask_ExitRadio(s32 state);
static u32 LoopedTask_ScrollRadio(s32 state);
static bool32 GetCurrentRadioLoopedTaskActive(void);
static u8 FindStation(s32 tuningPos);
static bool8 IsTeamRocketBroadcastMap(void);
static bool8 IsUnownBroadcastMap(const struct MapHeader *header);
static void PrintStationName(struct Pokenav_RadioGfx *gfx, u8 station);
static void PrintRadioText(struct Pokenav_RadioGfx *gfx, const u8 *text);
static void ClearRadioText(struct Pokenav_RadioGfx *gfx);
static void GenerateStationContent(struct Pokenav_Radio *radio, u8 station);
static void GenerateOPTSegment(struct Pokenav_Radio *radio);
static void GeneratePokemonMusicContent(struct Pokenav_Radio *radio, u32 *n, u32 *buf, bool32 isBen);

static const u16 sRadioUI_Pal[] = INCGFX_U16("graphics/pokenav/tr_radio/ui.pal", ".gbapal");
static const u32 sRadioUI_Gfx[] = INCGFX_U32("graphics/pokenav/tr_radio/ui_tiles.png", ".4bpp.smol");
static const u32 sRadioUI_Tilemap[] = INCGFX_U32("graphics/pokenav/tr_radio/ui_map.bin", ".smolTM");
static const u32 sRadioDial_Gfx[] = INCGFX_U32("graphics/pokenav/tr_radio/dial.png", ".4bpp.smol");

// Crystal frequencies (0-80) scaled to our range (0-63):
//   new = old * 63 / 80
// Session state does not consume flags, vars or change the save format.
static EWRAM_DATA u16 sTrainerRedRadioMusic = 0;
static EWRAM_DATA s32 sTrainerRedRadioTuning = 0;
static EWRAM_DATA bool8 sTrainerRedRadioDailyMusic = FALSE;

// The selected Past Archive track is kept stable while walking between maps.
// Changing the date invalidates the cache without using save variables.
static EWRAM_DATA u32 sTrainerRedPastArchiveDay;
static EWRAM_DATA u16 sTrainerRedPastArchiveSong;

static const u16 sTrainerRedPastArchiveSongs[] =
{
    // Four Kanto/FRLG originals.
    MUS_RG_ROUTE1,
    MUS_RG_ROUTE3,
    MUS_RG_ROUTE11,
    MUS_RG_ROUTE24,
    // Four Emerald originals, not among the seven tracks of Kanto Sound.
    MUS_LITTLEROOT,
    MUS_VERDANTURF,
    MUS_FALLARBOR,
    MUS_SLATEPORT,
};

static u32 GetPokemonMusicDay(void)
{
    RtcCalcLocalTime();
    return (u16)gLocalTime.days;
}

static bool32 IsPokemonMarchDay(void)
{
    return (GetPokemonMusicDay() & 1) == 0;
}

static u16 GetDailyPokemonMusic(void)
{
    u32 day = GetPokemonMusicDay();

    if ((day & 1) == 0)
        return MUS_HG_RADIO_MARCH;

    // Pick once on the first listen of a Past Archive day.
    if (sTrainerRedPastArchiveDay != day || sTrainerRedPastArchiveSong == MUS_NONE)
    {
        sTrainerRedPastArchiveDay = day;
        sTrainerRedPastArchiveSong = sTrainerRedPastArchiveSongs[Random() % ARRAY_COUNT(sTrainerRedPastArchiveSongs)];
    }
    return sTrainerRedPastArchiveSong;
}

// 0: standard rate, 1: half, 2: double.
// Apply only to the selected radio station and on maps where radio is active.
bool8 IsPokenavUnownRadioActive(void)
{
    return sTrainerRedRadioTuning == 41 && sTrainerRedRadioMusic == MUS_HG_RADIO_UNOWN;
}

u8 GetPokenavRadioEncounterModifier(u8 mapType)
{
    if (sTrainerRedRadioMusic == MUS_NONE || !Overworld_MapTypeAllowsTeleportAndFly(mapType))
        return 0;

    if (sTrainerRedRadioDailyMusic && sTrainerRedRadioTuning == 22 && IsPokemonMarchDay())
        return 2;
    if (sTrainerRedRadioTuning == 57 && sTrainerRedRadioMusic == MUS_HG_RADIO_LULLABY)
        return 1;

    return 0; // Past Archive and all other radio stations leave encounters unchanged.
}

static const u8 sRadioName_RocketFiveIsland[] = _("TEAM ROCKET");
static const u8 sRadioRocketFiveIsland1[] = _("… …Ahem, we are");
static const u8 sRadioRocketFiveIsland2[] = _("TEAM ROCKET!");
static const u8 sRadioRocketFiveIsland3[] = _("After much");
static const u8 sRadioRocketFiveIsland4a[] = _("preparation, we");
static const u8 sRadioRocketFiveIsland4[] = _("have risen again");
static const u8 sRadioRocketFiveIsland5[] = _("from the ashes!");
static const u8 sRadioRocketFiveIsland6[] = _("GIOVANNI!");
static const u8 sRadioRocketFiveIsland7[] = _("Can you hear?");

static const u8 *const sRadioLines_RocketFiveIsland[] =
{
    sRadioRocketFiveIsland1,
    sRadioRocketFiveIsland2,
    sRadioRocketFiveIsland3,
    sRadioRocketFiveIsland4a,
    sRadioRocketFiveIsland4,
    sRadioRocketFiveIsland5,
    sRadioRocketFiveIsland6,
    sRadioRocketFiveIsland7,
};

static bool8 IsRocketFiveIslandBroadcastMap(void)
{
    u8 group = gSaveBlock1Ptr->location.mapGroup;
    u8 number = gSaveBlock1Ptr->location.mapNum;

    return (group == MAP_GROUP(MAP_FIVE_ISLAND_MEADOW) && number == MAP_NUM(MAP_FIVE_ISLAND_MEADOW))
        || (group == MAP_GROUP(MAP_FIVE_ISLAND_ROCKET_WAREHOUSE) && number == MAP_NUM(MAP_FIVE_ISLAND_ROCKET_WAREHOUSE));
}

u16 GetPokenavRadioMusic(const struct MapHeader *header)
{
    if (IsPokenavUnownRadioActive())
        return IsUnownBroadcastMap(header)
            && (IsAlphUnownChamber(header->mapLayoutId) || Overworld_MapTypeAllowsTeleportAndFly(header->mapType))
            ? MUS_HG_RADIO_UNOWN : MUS_NONE;
    if (sTrainerRedRadioTuning == 62)
        return IsRocketFiveIslandBroadcastMap() && sTrainerRedRadioMusic == MUS_HG_RADIO_ROCKET
            ? MUS_HG_RADIO_ROCKET : MUS_NONE;
    // Do not keep playing Rocket's broadcast after leaving an allowed map.
    if (sTrainerRedRadioTuning == 63 && !IsTeamRocketBroadcastMap())
        return MUS_NONE;
    if (sTrainerRedRadioMusic != 0 && Overworld_MapTypeAllowsTeleportAndFly(header->mapType))
        return sTrainerRedRadioDailyMusic ? GetDailyPokemonMusic() : sTrainerRedRadioMusic;
    return MUS_NONE;
}

static const struct RadioChannelEntry sRadioChannels[] =
{
    { .tuningPos = 13, .station = RADIO_STATION_POKEMON_TALK,     .name = sRadioStationName_OaksPkmnTalk },
    { .tuningPos = 22, .station = RADIO_STATION_POKEMON_MUSIC,    .name = sRadioStationName_PokemonMusic },
    { .tuningPos = 32, .station = RADIO_STATION_BUENAS_PASSWORD,  .name = sRadioStationName_BuenasPassword },
    { .tuningPos =  5, .station = RADIO_STATION_HOENN_SOUND,     .name = sRadioStationName_HoennSound },
    { .tuningPos =  9, .station = RADIO_STATION_JOHTO_SOUND,     .name = sRadioStationName_JohtoSound },
    { .tuningPos = 41, .station = RADIO_STATION_UNOWN,            .name = sRadioStationName_Unown },
    { .tuningPos = 50, .station = RADIO_STATION_PLACES_AND_PEOPLE,.name = sRadioStationName_PlacesAndPeople },
    { .tuningPos = 57, .station = RADIO_STATION_LETS_ALL_SING,    .name = sRadioStationName_LetsAllSing },
    { .tuningPos = 61, .station = RADIO_STATION_POKE_FLUTE,       .name = sRadioStationName_PokeFlute },
    { .tuningPos = 25, .station = RADIO_STATION_HOENN_BROADCAST,  .name = sRadioStationName_HoennBroadcast },
    // TRAINER_RED_ROCKET_CELADON_20261028: canale Rocket, disponibile solo nelle mappe autorizzate.
    { .tuningPos = 62, .station = RADIO_STATION_ROCKET_FIVE_ISLAND, .name = sRadioName_RocketFiveIsland },
    { .tuningPos = 63, .station = RADIO_STATION_EVOLUTION, .name = sRadioStationName_Rocket },

};

static const u8 sRadioText_NoStation[] = _("- - - -");

static const u16 sRadioStationMusic[NUM_RADIO_STATIONS] =
{
    [RADIO_STATION_ROCKET_FIVE_ISLAND] = MUS_HG_RADIO_ROCKET,
    [RADIO_STATION_NONE]             = 0,
    [RADIO_STATION_POKEMON_TALK]     = MUS_HG_RADIO_OAK,
    [RADIO_STATION_POKEDEX_SHOW]     = MUS_HG_RADIO_OAK,
    [RADIO_STATION_POKEMON_MUSIC]    = MUS_HG_RADIO_MARCH,
    [RADIO_STATION_LUCKY_CHANNEL]    = MUS_HG_RADIO_JINGLE,
    [RADIO_STATION_BUENAS_PASSWORD]  = MUS_HG_RADIO_BUENA,
    [RADIO_STATION_UNOWN]            = MUS_HG_RADIO_UNOWN,
    [RADIO_STATION_PLACES_AND_PEOPLE]= MUS_HG_RADIO_OAK,
    [RADIO_STATION_LETS_ALL_SING]    = MUS_HG_RADIO_LULLABY,
    [RADIO_STATION_POKE_FLUTE]       = MUS_HG_RADIO_POKE_FLUTE,
    [RADIO_STATION_EVOLUTION]        = MUS_HG_RADIO_ROCKET,
    [RADIO_STATION_HOENN_BROADCAST]           = MUS_HG_RADIO_ROUTE201,
    [RADIO_STATION_HOENN_SOUND]      = MUS_HG_RADIO_ROUTE101,
    [RADIO_STATION_JOHTO_SOUND]      = MUS_HG_NEW_BARK,
};

static const u16 sHoennSoundSongs[] =
{
    MUS_ROUTE101,
    MUS_ROUTE104,
    MUS_ROUTE110,
    MUS_ROUTE113,
    MUS_ROUTE119,
    MUS_ROUTE120,
    MUS_ROUTE122,
};

#define NUM_HOENN_SOUND_SONGS ARRAY_COUNT(sHoennSoundSongs)

static const u16 sJohtoSoundSongs[] =
{
    MUS_HG_AZALEA,
    MUS_HG_CHERRYGROVE,
    MUS_HG_CIANWOOD,
    MUS_HG_DRAGONS_DEN,
    MUS_HG_ECRUTEAK,
    MUS_HG_GOLDENROD,
    MUS_HG_GYM,
    MUS_HG_ICE_PATH,
    MUS_HG_LIGHTHOUSE,
    MUS_HG_NEW_BARK,
    MUS_HG_ROUTE47,
    MUS_HG_RUINS_OF_ALPH,
    MUS_HG_UNION_CAVE,
    MUS_HG_VIOLET,
};

struct OPTRouteEntry
{
    u8 mapGroup;
    u8 mapNum;
};

static const struct OPTRouteEntry sOPTRoutes[] =
{
    { MAP_GROUP(MAP_ROUTE1), MAP_NUM(MAP_ROUTE1) },
    { MAP_GROUP(MAP_ROUTE2), MAP_NUM(MAP_ROUTE2) },
    { MAP_GROUP(MAP_ROUTE3), MAP_NUM(MAP_ROUTE3) },
    { MAP_GROUP(MAP_ROUTE4), MAP_NUM(MAP_ROUTE4) },
    { MAP_GROUP(MAP_ROUTE5), MAP_NUM(MAP_ROUTE5) },
    { MAP_GROUP(MAP_ROUTE6), MAP_NUM(MAP_ROUTE6) },
    { MAP_GROUP(MAP_ROUTE7), MAP_NUM(MAP_ROUTE7) },
    { MAP_GROUP(MAP_ROUTE8), MAP_NUM(MAP_ROUTE8) },
    { MAP_GROUP(MAP_ROUTE9), MAP_NUM(MAP_ROUTE9) },
    { MAP_GROUP(MAP_ROUTE10), MAP_NUM(MAP_ROUTE10) },
    { MAP_GROUP(MAP_ROUTE11), MAP_NUM(MAP_ROUTE11) },
    { MAP_GROUP(MAP_ROUTE12), MAP_NUM(MAP_ROUTE12) },
    { MAP_GROUP(MAP_ROUTE13), MAP_NUM(MAP_ROUTE13) },
    { MAP_GROUP(MAP_ROUTE14), MAP_NUM(MAP_ROUTE14) },
    { MAP_GROUP(MAP_ROUTE15), MAP_NUM(MAP_ROUTE15) },
    { MAP_GROUP(MAP_ROUTE16), MAP_NUM(MAP_ROUTE16) },
    { MAP_GROUP(MAP_ROUTE17), MAP_NUM(MAP_ROUTE17) },
    { MAP_GROUP(MAP_ROUTE18), MAP_NUM(MAP_ROUTE18) },
    { MAP_GROUP(MAP_ROUTE22), MAP_NUM(MAP_ROUTE22) },
    { MAP_GROUP(MAP_ROUTE24), MAP_NUM(MAP_ROUTE24) },
    { MAP_GROUP(MAP_ROUTE25), MAP_NUM(MAP_ROUTE25) },
};

#define NUM_OPT_ROUTES ARRAY_COUNT(sOPTRoutes)

// Day-of-week name table
static const u8 *const sDayOfWeekNames[] =
{
    COMPOUND_STRING("Sunday"), COMPOUND_STRING("Monday"),
    COMPOUND_STRING("Tuesday"), COMPOUND_STRING("Wednesday"),
    COMPOUND_STRING("Thursday"), COMPOUND_STRING("Friday"),
    COMPOUND_STRING("Saturday"),
};

static const u16 sPnPPlaces[] =
{
    MAPSEC_PALLET_TOWN,
    MAPSEC_ROUTE_22,
    MAPSEC_PEWTER_CITY,
    MAPSEC_CERULEAN_CITY,
    MAPSEC_ROUTE_12,
    MAPSEC_ROUTE_11,
    MAPSEC_ROUTE_16,
    MAPSEC_ROUTE_14,
    MAPSEC_CINNABAR_ISLAND,
};

// Buena's password categories
enum BuenaPasswordType
{
    BUENA_MON,
    BUENA_ITEM,
    BUENA_MOVE,
    BUENA_STRING,
};

struct BuenaPasswordEntry
{
    u8 type;
    u16 value;
};

static const struct BuenaPasswordEntry sBuenaPasswords[][3] =
{
    // Johto Starters
    {{ BUENA_MON, SPECIES_CYNDAQUIL }, { BUENA_MON, SPECIES_TOTODILE }, { BUENA_MON, SPECIES_CHIKORITA }},
    // Beverages
    {{ BUENA_ITEM, ITEM_FRESH_WATER }, { BUENA_ITEM, ITEM_SODA_POP }, { BUENA_ITEM, ITEM_LEMONADE }},
    // Healing Items
    {{ BUENA_ITEM, ITEM_POTION }, { BUENA_ITEM, ITEM_ANTIDOTE }, { BUENA_ITEM, ITEM_PARALYZE_HEAL }},
    // Balls
    {{ BUENA_ITEM, ITEM_POKE_BALL }, { BUENA_ITEM, ITEM_GREAT_BALL }, { BUENA_ITEM, ITEM_ULTRA_BALL }},
    // Pokemon 1
    {{ BUENA_MON, SPECIES_PIKACHU }, { BUENA_MON, SPECIES_RATTATA }, { BUENA_MON, SPECIES_GEODUDE }},
    // Pokemon 2
    {{ BUENA_MON, SPECIES_HOOTHOOT }, { BUENA_MON, SPECIES_SPINARAK }, { BUENA_MON, SPECIES_DROWZEE }},
    // Johto Towns
    {{ BUENA_STRING, 0 }, { BUENA_STRING, 1 }, { BUENA_STRING, 2 }},
    // Types
    {{ BUENA_STRING, 3 }, { BUENA_STRING, 4 }, { BUENA_STRING, 5 }},
    // Moves
    {{ BUENA_MOVE, MOVE_TACKLE }, { BUENA_MOVE, MOVE_GROWL }, { BUENA_MOVE, MOVE_MUD_SLAP }},
    // X Items
    {{ BUENA_ITEM, ITEM_X_ATTACK }, { BUENA_ITEM, ITEM_X_DEFENSE }, { BUENA_ITEM, ITEM_X_SPEED }},
    // Radio Stations
    {{ BUENA_STRING, 6 }, { BUENA_STRING, 7 }, { BUENA_STRING, 8 }},
};

#define NUM_BUENA_CATEGORIES ARRAY_COUNT(sBuenaPasswords)

static const u8 *const sBuenaStringPasswords[] =
{
    sRadioBuenaPassword_NewBarkTown,
    sRadioBuenaPassword_CherrygroveCity,
    sRadioBuenaPassword_AzaleaTown,
    sRadioBuenaPassword_Flying,
    sRadioBuenaPassword_Bug,
    sRadioBuenaPassword_Grass,
    sRadioBuenaPassword_PkmnTalk,
    sRadioBuenaPassword_PkmnMusic,
    sRadioBuenaPassword_LuckyChannel,
};

static const struct CompressedSpriteSheet sRadioDialSpriteSheet =
{
    .data = sRadioDial_Gfx,
    .size = 16 * 16 / 2,
    .tag = GFXTAG_RADIO_DIAL,
};

static const struct SpritePalette sRadioDialSpritePalette =
{
    .data = sRadioUI_Pal,
    .tag = PALTAG_RADIO_DIAL,
};

static const struct OamData sRadioDialOamData =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
};

static const struct SpriteTemplate sRadioDialSpriteTemplate =
{
    .tileTag = GFXTAG_RADIO_DIAL,
    .paletteTag = PALTAG_RADIO_DIAL,
    .oam = &sRadioDialOamData,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

// Station name window: inside the text box area
static const struct WindowTemplate sStationNameWindowTemplate =
{
    .bg = 1,
    .tilemapLeft = 6,
    .tilemapTop = 8,
    .width = 19,
    .height = 4,
    .paletteNum = 2,
    .baseBlock = 200,
};

static const u8 sStationNameTextColors[] = {TEXT_COLOR_TRANSPARENT, 7, 5};

// Radio text window: bottom of screen for scrolling dialogue
static const struct WindowTemplate sRadioTextWindowTemplate =
{
    .bg = 1,
    .tilemapLeft = 1,
    .tilemapTop = 13,
    .width = 28,
    .height = 4,
    .paletteNum = RADIO_TEXT_PALETTE,
    .baseBlock = 1,
};

static const u8 sRadioTextColors[] = {TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY};

static const struct BgTemplate sRadioBgTemplates[] =
{
    {
        .bg = 1,
        .charBaseIndex = 3,
        .mapBaseIndex = 0x1F,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 1,
        .baseTile = 0
    },
    {
        .bg = 2,
        .charBaseIndex = 2,
        .mapBaseIndex = 0x06,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 2,
        .baseTile = 0
    },
};

static const LoopedTask sRadioLoopTaskFuncs[] =
{
    [POKENAV_RADIO_FUNC_NONE] = NULL,
    [POKENAV_RADIO_FUNC_TUNE] = LoopedTask_TuneRadio,
    [POKENAV_RADIO_FUNC_EXIT] = LoopedTask_ExitRadio,
    [POKENAV_RADIO_FUNC_SCROLL] = LoopedTask_ScrollRadio,
};

// ========================================
// Station content generation
// ========================================

static void GetBuenaPasswordString(u8 *dest, u32 category, u32 word)
{
    const struct BuenaPasswordEntry *entry = &sBuenaPasswords[category][word];
    switch (entry->type)
    {
    case BUENA_MON:
        StringCopy(dest, GetSpeciesName(entry->value));
        break;
    case BUENA_ITEM:
        CopyItemName(entry->value, dest);
        break;
    case BUENA_MOVE:
        StringCopy(dest, GetMoveName(entry->value));
        break;
    case BUENA_STRING:
        StringCopy(dest, sBuenaStringPasswords[entry->value]);
        break;
    }
}

static u16 PickWildSpeciesFromRoute(u8 mapGroup, u8 mapNum)
{
    u32 i;
    for (i = 0; gWildMonHeaders[i].mapGroup != MAP_GROUP(MAP_UNDEFINED); i++)
    {
        if (gWildMonHeaders[i].mapGroup == mapGroup && gWildMonHeaders[i].mapNum == mapNum)
        {
            enum TimeOfDay tod = Random() % TIMES_OF_DAY_COUNT;
            const struct WildPokemonInfo *info;

            info = gWildMonHeaders[i].encounterTypes[tod].landMonsInfo;
            if (info != NULL && info->wildPokemon != NULL)
            {
                // Pick from the middle slots (2-4) like Crystal
                u32 slot = 2 + (Random() % 3);
                return info->wildPokemon[slot].species;
            }
            // Fallback: try any time of day with land mons
            for (tod = TIME_MORNING; tod < TIMES_OF_DAY_COUNT; tod++)
            {
                info = gWildMonHeaders[i].encounterTypes[tod].landMonsInfo;
                if (info != NULL && info->wildPokemon != NULL)
                    return info->wildPokemon[2 + (Random() % 3)].species;
            }
        }
    }
    return SPECIES_PIDGEY;
}

static const u8 sRadioText_KantoSwarmTitle[] = _("OAK: Swarm report!");
static const u8 sRadioText_KantoSwarmAround[] = _("are swarming around");
static const u8 sRadioText_KantoSwarmVisit[] = _("Go and take a look!");

// Five lines plus the ten-line original report fit MAX_RADIO_LINES exactly.
STATIC_ASSERT(OPT_REPORT_LINES + 5 <= MAX_RADIO_LINES, KantoSwarmRadioLinesFit);
STATIC_ASSERT(NUM_RADIO_LINE_BUFS >= 2, KantoSwarmRadioBuffersFit);

static u32 AppendKantoSwarmRadioLines(struct Pokenav_Radio *radio, u32 n)
{
    struct KantoSwarmEvent event;
    const struct MapHeader *header;
    if (!KantoSwarm_GetEvent(&event))
        return n;
    header = Overworld_GetMapHeaderByGroupAndId(event.mapGroup, event.mapNum);
    StringCopy(radio->lineBuffers[0], GetSpeciesName(event.species));
    GetMapName(radio->lineBuffers[1], header->regionMapSectionId, 0);
    radio->lines[n++] = sRadioText_KantoSwarmTitle;
    radio->lines[n++] = radio->lineBuffers[0];
    radio->lines[n++] = sRadioText_KantoSwarmAround;
    radio->lines[n++] = radio->lineBuffers[1];
    radio->lines[n++] = sRadioText_KantoSwarmVisit;
    return n;
}

static void GenerateOPTSegment(struct Pokenav_Radio *radio)
{
    u32 n = 0;
    u32 buf = 0;
    u8 *dst;

    switch (radio->optPhase)
    {
    case OPT_PHASE_INTRO:
        radio->lines[n++] = sRadioText_OPT_Intro;
        radio->lines[n++] = sRadioText_OPT_WithMeMary;
        n = AppendKantoSwarmRadioLines(radio, n);
        radio->optPhase = OPT_PHASE_POKEMON;
        break;

    case OPT_PHASE_POKEMON:
    {
        u32 routeIdx = Random() % NUM_OPT_ROUTES;
        u8 mg = sOPTRoutes[routeIdx].mapGroup;
        u8 mn = sOPTRoutes[routeIdx].mapNum;
        u16 species = PickWildSpeciesFromRoute(mg, mn);
        const u8 *speciesName = GetSpeciesName(species);
        const struct MapHeader *header = Overworld_GetMapHeaderByGroupAndId(mg, mn);

        // "OAK: Bayleef"
        dst = radio->lineBuffers[buf];
        StringCopy(dst, sRadioText_OPT_OakPrefix);
        StringAppend(dst, speciesName);
        radio->lines[n++] = radio->lineBuffers[buf++];

        // "may be seen around Route 29."
        dst = radio->lineBuffers[buf];
        StringCopy(dst, sRadioText_OPT_SeenAround);
        {
            u8 *end = dst + StringLength(dst);
            *end++ = CHAR_SPACE;
            *end = EOS;
        }
        {
            u8 mapNameBuf[24];
            GetMapName(mapNameBuf, header->regionMapSectionId, 0);
            StringAppend(dst, mapNameBuf);
        }
        {
            u8 *end = dst + StringLength(dst);
            *end++ = CHAR_PERIOD;
            *end = EOS;
        }
        radio->lines[n++] = radio->lineBuffers[buf++];

        // "MARY: Bayleef's"
        dst = radio->lineBuffers[buf];
        StringCopy(dst, sRadioText_OPT_MaryPrefix);
        StringAppend(dst, speciesName);
        StringAppend(dst, sRadioText_OPT_MaryIs);
        radio->lines[n++] = radio->lineBuffers[buf++];

        // "sweet and adorably cute."
        dst = radio->lineBuffers[buf];
        StringCopy(dst, sRadioText_OPT_Adverbs[Random() % ARRAY_COUNT(sRadioText_OPT_Adverbs)]);
        {
            u8 *end = dst + StringLength(dst);
            *end++ = CHAR_SPACE;
            *end = EOS;
        }
        StringAppend(dst, sRadioText_OPT_Adjectives[Random() % ARRAY_COUNT(sRadioText_OPT_Adjectives)]);
        radio->lines[n++] = radio->lineBuffers[buf++];

        radio->optSegmentCounter--;
        if (radio->optSegmentCounter == 0)
            radio->optPhase = OPT_PHASE_INTERLUDE;
        break;
    }

    case OPT_PHASE_INTERLUDE:
        PlayNewMapMusic(MUS_HG_RADIO_JINGLE);
        radio->currentMusic = MUS_HG_RADIO_JINGLE;
        radio->lines[n++] = sRadioText_OPT_PokemonChannel;
        radio->optPhase = OPT_PHASE_REPORT;
        radio->needsScroll = FALSE;
        radio->numLines = n;
        radio->currentLine = 0;
        radio->scrollTimer = OPT_INTERLUDE_DELAY;
        return;

    case OPT_PHASE_REPORT:
    {
        u32 reportIdx = Random() % NUM_OPT_REPORTS;
        u32 i;
        PlayNewMapMusic(MUS_HG_RADIO_OAK);
        radio->currentMusic = MUS_HG_RADIO_OAK;
        n = AppendKantoSwarmRadioLines(radio, n);
        for (i = 0; i < OPT_REPORT_LINES; i++)
            radio->lines[n++] = sOPT_Reports[reportIdx][i];
        radio->optPhase = OPT_PHASE_POKEMON;
        radio->optSegmentCounter = OPT_SEGMENTS_PER_CYCLE;
        break;
    }
    }

    radio->numLines = n;
    radio->currentLine = 0;
    radio->scrollTimer = RADIO_SCROLL_DELAY;
}

#define RADIO_LINE_PIXEL_WIDTH (28 * 8 - 4)

static bool8 IsRadioBreakChar(u8 c)
{
    return c == CHAR_SPACE || c == CHAR_NEWLINE
        || c == CHAR_PROMPT_SCROLL || c == CHAR_PROMPT_CLEAR;
}

static const u8 *SkipRadioBreakChars(const u8 *text)
{
    while (*text != EOS && IsRadioBreakChar(*text))
        text++;
    return text;
}

// Find the end of the current word (run of non-break, non-EOS chars)
static const u8 *FindWordEnd(const u8 *text)
{
    while (*text != EOS && !IsRadioBreakChar(*text))
        text++;
    return text;
}

static u32 WrapDexTextIntoLines(struct Pokenav_Radio *radio, const u8 *text, u32 *n, u32 *buf)
{
    u32 linesAdded = 0;

    text = SkipRadioBreakChars(text);

    while (*text != EOS && *buf < NUM_RADIO_LINE_BUFS && *n < MAX_RADIO_LINES)
    {
        u8 *dst = radio->lineBuffers[*buf];
        u32 pos = 0;
        dst[0] = EOS;

        while (*text != EOS)
        {
            const u8 *wordStart = text;
            const u8 *wordEnd = FindWordEnd(wordStart);
            u32 wordLen = wordEnd - wordStart;
            u32 needSpace = (pos > 0) ? 1 : 0;

            if (pos + needSpace + wordLen >= RADIO_LINE_BUF_SIZE)
                break;

            // Trial: append space + word, check pixel width
            if (needSpace)
                dst[pos++] = CHAR_SPACE;
            memcpy(&dst[pos], wordStart, wordLen);
            pos += wordLen;
            dst[pos] = EOS;

            if (GetStringWidth(FONT_NORMAL, dst, -1) > RADIO_LINE_PIXEL_WIDTH)
            {
                // Undo: this word doesn't fit
                pos -= wordLen + needSpace;
                dst[pos] = EOS;
                break;
            }

            text = SkipRadioBreakChars(wordEnd);
        }

        if (pos == 0)
            break;

        dst[pos] = EOS;
        radio->lines[(*n)++] = radio->lineBuffers[(*buf)++];
        linesAdded++;
    }
    return linesAdded;
}

static void GeneratePokemonMusicContent(struct Pokenav_Radio *radio, u32 *n, u32 *buf, bool32 isBen)
{
    u32 dayOfWeek = GetDayOfWeek();
    bool32 isEvenDay = isBen && IsPokemonMarchDay(); // Ben: March/Past Archive; Fern: Lullaby.
    u8 *dst;

    if (isBen)
    {
        radio->lines[(*n)++] = sRadioText_BenIntro;
        radio->lines[(*n)++] = sRadioText_BenIntro2;
    }
    else
    {
        radio->lines[(*n)++] = sRadioText_FernIntro;
        radio->lines[(*n)++] = sRadioText_FernIntro2;
    }

    dst = radio->lineBuffers[*buf];
    StringCopy(dst, sRadioText_BenFern_TodayIs);
    StringAppend(dst, sDayOfWeekNames[(dayOfWeek + ARRAY_COUNT(sDayOfWeekNames) - 1) % ARRAY_COUNT(sDayOfWeekNames)]);
    {
        u8 *end = dst + StringLength(dst);
        *end++ = CHAR_COMMA;
        *end = EOS;
    }
    radio->lines[(*n)++] = radio->lineBuffers[(*buf)++];

    if (isBen && !isEvenDay)
    {
        radio->lines[(*n)++] = sRadioText_BenFern_ArchiveIntro;
        radio->lines[(*n)++] = sRadioText_BenFern_PastArchive;
    }
    else
    {
        radio->lines[(*n)++] = isEvenDay ? sRadioText_BenFern_JamTo : sRadioText_BenFern_ChillTo;
        radio->lines[(*n)++] = isEvenDay ? sRadioText_BenFern_March : sRadioText_BenFern_Lullaby;
    }
}

static u32 GetRadioDailySeed(u32 day)
{
    u32 trainerId = gSaveBlock2Ptr->playerTrainerId[0]
        | (gSaveBlock2Ptr->playerTrainerId[1] << 8)
        | (gSaveBlock2Ptr->playerTrainerId[2] << 16)
        | ((u32)gSaveBlock2Ptr->playerTrainerId[3] << 24);
    return (trainerId ^ (day * 1103515245u + 12345u)) % 100000u;
}

static u32 GetOrGenerateLuckyNumber(void)
{
    RtcCalcLocalTime();
    return GetRadioDailySeed(RtcGetLocalDayCount());
}

static void GetBuenaPasswordForDay(u32 day, u32 *outCategory, u32 *outWord)
{
    u32 seed = GetRadioDailySeed(day);
    *outCategory = (seed / 3) % NUM_BUENA_CATEGORIES;
    *outWord = seed % 3;
}

// Saved daily state uses 18 audited, previously unused FRLG flags:
// bits 0..15 = full RTC day, bits 16..17 = unheard/heard/verified/claimed.
// This leaves all existing event variables and the save layout unchanged.
static EWRAM_DATA u32 sBuenaQuizDay = 0;
static EWRAM_DATA u8 sBuenaQuizCorrectChoice = 0;
static EWRAM_DATA bool8 sBuenaQuizActive = FALSE;

static const u16 sBuenaPrizeItems[] =
{
    ITEM_X_ATTACK, ITEM_X_DEFENSE, ITEM_X_SP_ATK, ITEM_X_SP_DEF,
    ITEM_X_SPEED, ITEM_X_ACCURACY, ITEM_DIRE_HIT, ITEM_GUARD_SPEC,
};

static u32 BuenaPassword_GetCurrentDay(void)
{
    RtcCalcLocalTime();
    return RtcGetLocalDayCount();
}

static u32 BuenaPassword_ReadState(u32 day)
{
    u32 packed = 0;
    u32 bit;
    for (bit = 0; bit < BUENA_DAILY_FLAG_COUNT; bit++)
    {
        if (FlagGet(FLAG_BUENA_DAILY_START + bit))
            packed |= 1u << bit;
    }
    if ((packed & 0xFFFFu) != day)
        return BUENA_STATE_UNHEARD;
    return packed >> 16;
}

static void BuenaPassword_WriteState(u32 day, u32 state)
{
    u32 packed = (day & 0xFFFFu) | (state << 16);
    u32 bit;
    for (bit = 0; bit < BUENA_DAILY_FLAG_COUNT; bit++)
    {
        if (packed & (1u << bit))
            FlagSet(FLAG_BUENA_DAILY_START + bit);
        else
            FlagClear(FLAG_BUENA_DAILY_START + bit);
    }
}

static void BuenaPassword_RecordHeard(struct Pokenav_Radio *radio)
{
    u32 day = BuenaPassword_GetCurrentDay();
    if (radio->currentStation == RADIO_STATION_BUENAS_PASSWORD
     && radio->currentLine == BUENA_PASSWORD_LINE
     && radio->buenaBroadcastDay == day
     && BuenaPassword_ReadState(day) == BUENA_STATE_UNHEARD)
        BuenaPassword_WriteState(day, BUENA_STATE_HEARD);
}

u16 BuenaPassword_PrepareQuiz(void)
{
    u32 day = BuenaPassword_GetCurrentDay();
    u32 state = BuenaPassword_ReadState(day);
    u32 category, word, rotation;

    sBuenaQuizActive = FALSE;
    if (!CheckBagHasItem(ITEM_VS_SEEKER, 1) || state == BUENA_STATE_UNHEARD)
        return BUENA_QUIZ_NEED_RADIO;
    if (state == BUENA_STATE_CLAIMED)
        return BUENA_QUIZ_ALREADY_CLAIMED;
    if (state == BUENA_STATE_VERIFIED)
        return BUENA_QUIZ_PENDING_PRIZE;

    GetBuenaPasswordForDay(day, &category, &word);
    rotation = Random() % 3;
    GetBuenaPasswordString(gStringVar1, category, rotation);
    GetBuenaPasswordString(gStringVar2, category, (rotation + 1) % 3);
    GetBuenaPasswordString(gStringVar3, category, (rotation + 2) % 3);
    sBuenaQuizCorrectChoice = (word + 3 - rotation) % 3;
    sBuenaQuizDay = day;
    sBuenaQuizActive = TRUE;
    return BUENA_QUIZ_READY;
}

u16 BuenaPassword_CheckAnswer(void)
{
    u32 answer = gSpecialVar_Result;
    u32 day = BuenaPassword_GetCurrentDay();
    bool32 active = sBuenaQuizActive;

    sBuenaQuizActive = FALSE;
    if (answer >= 3)
        return BUENA_ANSWER_CANCEL;
    if (!active || day != sBuenaQuizDay
     || !CheckBagHasItem(ITEM_VS_SEEKER, 1)
     || BuenaPassword_ReadState(day) != BUENA_STATE_HEARD)
        return BUENA_ANSWER_EXPIRED;
    if (answer != sBuenaQuizCorrectChoice)
        return BUENA_ANSWER_WRONG;

    BuenaPassword_WriteState(day, BUENA_STATE_VERIFIED);
    return BUENA_ANSWER_CORRECT;
}

u16 BuenaPassword_GivePrize(void)
{
    u32 day = BuenaPassword_GetCurrentDay();
    u32 state = BuenaPassword_ReadState(day);
    u16 item;

    sBuenaQuizActive = FALSE;
    if (state == BUENA_STATE_CLAIMED)
        return BUENA_PRIZE_ALREADY_CLAIMED;
    if (state != BUENA_STATE_VERIFIED || !CheckBagHasItem(ITEM_VS_SEEKER, 1))
        return BUENA_PRIZE_NOT_ELIGIBLE;

    // Daily pseudorandom prize: bag-full retries cannot reroll the reward.
    item = sBuenaPrizeItems[GetRadioDailySeed(day) % ARRAY_COUNT(sBuenaPrizeItems)];
    if (!AddBagItem(item, 1))
        return BUENA_PRIZE_BAG_FULL;

    BuenaPassword_WriteState(day, BUENA_STATE_CLAIMED);
    gSpecialVar_0x8000 = item;
    return BUENA_PRIZE_GIVEN;
}

static void GenerateStationContent(struct Pokenav_Radio *radio, u8 station)
{
    u32 n = 0;
    u32 buf = 0;
    u8 *dst;

    switch (station)
    {
    case RADIO_STATION_POKEMON_TALK:
        radio->optPhase = OPT_PHASE_INTRO;
        radio->optSegmentCounter = OPT_SEGMENTS_PER_CYCLE;
        GenerateOPTSegment(radio);
        return;

    case RADIO_STATION_POKEDEX_SHOW:
    {
        enum NationalDexOrder natDex;
        u16 species;
        u32 caughtCount = 0;
        u32 pick, seen;

        for (natDex = 1; natDex <= NATIONAL_DEX_COUNT; natDex++)
        {
            if (GetSetPokedexFlag(natDex, FLAG_GET_CAUGHT))
                caughtCount++;
        }

        if (caughtCount > 0)
        {
            pick = Random() % caughtCount;
            seen = 0;
            for (natDex = 1; natDex <= NATIONAL_DEX_COUNT; natDex++)
            {
                if (GetSetPokedexFlag(natDex, FLAG_GET_CAUGHT))
                {
                    if (seen == pick)
                        break;
                    seen++;
                }
            }

            species = NationalPokedexNumToSpecies(natDex);
            if (species != SPECIES_NONE)
            {
                const u8 *speciesName = GetSpeciesName(species);
                const u8 *dexText = GetSpeciesPokedexDescription(species);

                radio->lines[n++] = sRadioText_PokedexShow_Intro;

                dst = radio->lineBuffers[buf];
                StringCopy(dst, sRadioText_PokedexShow_TodaysPrefix);
                StringAppend(dst, speciesName);
                {
                    u8 *end = dst + StringLength(dst);
                    *end++ = CHAR_EXCL_MARK;
                    *end = EOS;
                }
                radio->lines[n++] = radio->lineBuffers[buf++];

                if (dexText != NULL)
                    WrapDexTextIntoLines(radio, dexText, &n, &buf);
            }
        }
        break;
    }

    case RADIO_STATION_POKEMON_MUSIC:
        radio->pokemonMusicDay = GetPokemonMusicDay();
        radio->pokemonMusicDayTimer = 0;
        GeneratePokemonMusicContent(radio, &n, &buf, TRUE);
        break;

    case RADIO_STATION_LETS_ALL_SING:
        GeneratePokemonMusicContent(radio, &n, &buf, FALSE);
        break;

    case RADIO_STATION_LUCKY_CHANNEL:
    {
        u32 luckyNum = GetOrGenerateLuckyNumber();

        radio->lines[n++] = sRadioText_LC1;
        radio->lines[n++] = sRadioText_LC2;
        radio->lines[n++] = sRadioText_LC3;
        radio->lines[n++] = sRadioText_LC4;
        radio->lines[n++] = sRadioText_LC5;

        dst = radio->lineBuffers[buf];
        ConvertIntToDecimalStringN(dst, luckyNum, STR_CONV_MODE_LEADING_ZEROS, 5);
        {
            u8 *end = dst + StringLength(dst);
            *end++ = CHAR_EXCL_MARK;
            *end = EOS;
        }
        radio->lines[n++] = radio->lineBuffers[buf++];

        radio->lines[n++] = sRadioText_LC_Repeat;
        radio->lines[n++] = sRadioText_LC5;

        dst = radio->lineBuffers[buf];
        ConvertIntToDecimalStringN(dst, luckyNum, STR_CONV_MODE_LEADING_ZEROS, 5);
        {
            u8 *end = dst + StringLength(dst);
            *end++ = CHAR_EXCL_MARK;
            *end = EOS;
        }
        radio->lines[n++] = radio->lineBuffers[buf++];

        radio->lines[n++] = sRadioText_LC_Match;
        radio->lines[n++] = sRadioText_LC_Tower;

        if (Random() % 2 == 0)
        {
            radio->lines[n++] = sRadioText_LC_Drag1;
            radio->lines[n++] = sRadioText_LC_Drag2;
        }
        break;
    }

    case RADIO_STATION_BUENAS_PASSWORD:
    {
        u32 category, word;
        radio->buenaBroadcastDay = BuenaPassword_GetCurrentDay();
        GetBuenaPasswordForDay(radio->buenaBroadcastDay, &category, &word);

        radio->lines[n++] = sRadioText_Buena1;
        radio->lines[n++] = sRadioText_Buena2;
        radio->lines[n++] = sRadioText_Buena3;

        dst = radio->lineBuffers[buf];
        GetBuenaPasswordString(gStringVar1, category, word);
        StringExpandPlaceholders(dst, sRadioText_Buena4);
        radio->lines[n++] = radio->lineBuffers[buf++];

        radio->lines[n++] = sRadioText_Buena5;
        radio->lines[n++] = sRadioText_Buena6;
        radio->lines[n++] = sRadioText_Buena7;
        break;
    }

    case RADIO_STATION_PLACES_AND_PEOPLE:
    {
        bool32 doPeople = (Random() % 2) == 0;

        radio->lines[n++] = sRadioText_PnP_Intro;
        radio->lines[n++] = sRadioText_PnP_Intro2;

        while (n < MAX_RADIO_LINES - 1 && buf < NUM_RADIO_LINE_BUFS)
        {
            if (doPeople)
            {
                u16 trainerId = GetTrainerIdxByRematchIdx(Random() % REMATCH_TABLE_ENTRIES);

                dst = radio->lineBuffers[buf];
                StringCopy(dst, GetTrainerClassNameFromId(trainerId));
                StringAppend(dst, sRadioText_PnP_Space);
                StringAppend(dst, GetTrainerNameFromId(trainerId));
                radio->lines[n++] = radio->lineBuffers[buf++];
            }
            else
            {
                u8 mapNameBuf[24];
                u16 mapsec = sPnPPlaces[Random() % ARRAY_COUNT(sPnPPlaces)];
                GetMapName(mapNameBuf, mapsec, 0);

                dst = radio->lineBuffers[buf];
                StringCopy(dst, mapNameBuf);
                radio->lines[n++] = radio->lineBuffers[buf++];
            }

            radio->lines[n++] = sRadioText_PnP_PeopleAdj[Random() % ARRAY_COUNT(sRadioText_PnP_PeopleAdj)];

            if (Random() % 256 < 10)
                break;
            doPeople = (Random() % 2) == 0;
        }
        break;
    }

    case RADIO_STATION_HOENN_BROADCAST:
        radio->lines[n++] = sRadioText_HoennBroadcast1;
        radio->lines[n++] = sRadioText_HoennBroadcast2;
        radio->lines[n++] = sRadioText_HoennBroadcast3;
        radio->lines[n++] = sRadioText_HoennBroadcast4;
        break;

    case RADIO_STATION_HOENN_SOUND:
        radio->lines[n++] = sRadioText_Hoenn1;
        radio->lines[n++] = sRadioText_Hoenn2;
        radio->lines[n++] = sRadioText_Hoenn3;
        radio->lines[n++] = sRadioText_Hoenn4;
        break;

    case RADIO_STATION_JOHTO_SOUND:
        radio->lines[n++] = sRadioText_JohtoSound1;
        radio->lines[n++] = sRadioText_JohtoSound2;
        radio->lines[n++] = sRadioText_JohtoSound3;
        break;

    case RADIO_STATION_EVOLUTION:
        radio->lines[n++] = sRadioText_Rocket1;
        radio->lines[n++] = sRadioText_Rocket2;
        radio->lines[n++] = sRadioText_Rocket3;
        radio->lines[n++] = sRadioText_Rocket4;
        radio->lines[n++] = sRadioText_Rocket5;
        radio->lines[n++] = sRadioText_Rocket6;
        radio->lines[n++] = sRadioText_Rocket7;
        radio->lines[n++] = sRadioText_Rocket8;
        break;

    case RADIO_STATION_ROCKET_FIVE_ISLAND:
        for (u8 i = 0; i < ARRAY_COUNT(sRadioLines_RocketFiveIsland); i++)
            radio->lines[n++] = sRadioLines_RocketFiveIsland[i];
        break;

    case RADIO_STATION_UNOWN:
    case RADIO_STATION_POKE_FLUTE:
        break;

    default:
        break;
    }

    radio->numLines = n;
    radio->currentLine = 0;
    radio->scrollTimer = RADIO_SCROLL_DELAY;
    radio->needsScroll = FALSE;
}

// ========================================
// Core radio logic
// ========================================

bool32 PokenavCallback_Init_Radio(void)
{
    struct Pokenav_Radio *radio = AllocSubstruct(POKENAV_SUBSTRUCT_RADIO, sizeof(struct Pokenav_Radio));
    if (!radio)
        return FALSE;

    memset(radio, 0, sizeof(*radio));
    radio->callback = HandleRadioInput;
    radio->tuningPos = sTrainerRedRadioTuning;
    radio->currentStation = FindStation(radio->tuningPos);
    radio->numLines = 0;
    radio->currentLine = 0;
    radio->scrollTimer = 0;
    radio->needsScroll = FALSE;
    radio->currentMusic = GetCurrentMapMusic();
    return TRUE;
}

s32 GetRadioTuningPos(void)
{
    struct Pokenav_Radio *radio = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO);
    return radio->tuningPos;
}

u32 GetRadioCallback(void)
{
    struct Pokenav_Radio *radio = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO);
    return radio->callback();
}

void FreeRadioSubstruct1(void)
{
    struct Pokenav_Radio *radio = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO);
    if (radio != NULL)
    {
        sTrainerRedRadioTuning = radio->tuningPos;
        sTrainerRedRadioMusic = radio->currentStation == RADIO_STATION_NONE ? 0 : radio->currentMusic;
        sTrainerRedRadioDailyMusic = radio->currentStation == RADIO_STATION_POKEMON_MUSIC;
        FreePokenavSubstruct(POKENAV_SUBSTRUCT_RADIO);
        PlayNewMapMusic(GetCurrLocationDefaultMusic());
    }
}

// TRAINER_RED_ROCKET_CELADON_20261028: restrizione per mappa reale (non per regione).
static bool8 IsTeamRocketBroadcastMap(void)
{
    u8 group = gSaveBlock1Ptr->location.mapGroup;
    u8 number = gSaveBlock1Ptr->location.mapNum;
    return (group == MAP_GROUP(MAP_CELADON_CITY_GAME_CORNER) && number == MAP_NUM(MAP_CELADON_CITY_GAME_CORNER))
     || (group == MAP_GROUP(MAP_ROCKET_HIDEOUT_B1F) && number == MAP_NUM(MAP_ROCKET_HIDEOUT_B1F))
     || (group == MAP_GROUP(MAP_ROCKET_HIDEOUT_B2F) && number == MAP_NUM(MAP_ROCKET_HIDEOUT_B2F))
     || (group == MAP_GROUP(MAP_ROCKET_HIDEOUT_B3F) && number == MAP_NUM(MAP_ROCKET_HIDEOUT_B3F))
     || (group == MAP_GROUP(MAP_ROCKET_HIDEOUT_B4F) && number == MAP_NUM(MAP_ROCKET_HIDEOUT_B4F))
     || (group == MAP_GROUP(MAP_ROCKET_HIDEOUT_ELEVATOR) && number == MAP_NUM(MAP_ROCKET_HIDEOUT_ELEVATOR));
}

static bool8 IsUnownBroadcastMap(const struct MapHeader *header)
{
    if (IsAlphUnownChamber(header->mapLayoutId)
     || header->mapLayoutId == LAYOUT_RUINS_OF_ALPH_OUTSIDE
     || header->mapLayoutId == LAYOUT_SEVEN_ISLAND_TANOBY_RUINS)
        return TRUE;

    switch (header->regionMapSectionId)
    {
    case MAPSEC_TANOBY_CHAMBERS:
    case MAPSEC_MONEAN_CHAMBER:
    case MAPSEC_LIPTOO_CHAMBER:
    case MAPSEC_WEEPTH_CHAMBER:
    case MAPSEC_DILFORD_CHAMBER:
    case MAPSEC_SCUFIB_CHAMBER:
    case MAPSEC_RIXY_CHAMBER:
    case MAPSEC_VIAPOIS_CHAMBER:
        return TRUE;
    default:
        return FALSE;
    }
}

static bool8 IsStationAvailable(u8 station)
{
    if (station == RADIO_STATION_ROCKET_FIVE_ISLAND)
        return IsRocketFiveIslandBroadcastMap();
    if (station == RADIO_STATION_EVOLUTION)
        return IsTeamRocketBroadcastMap();
    if (station == RADIO_STATION_UNOWN)
        return IsUnownBroadcastMap(&gMapHeader);
    return station < NUM_RADIO_STATIONS;
}

static u8 FindStation(s32 tuningPos)
{
    u32 i;
    for (i = 0; i < ARRAY_COUNT(sRadioChannels); i++)
    {
        if (sRadioChannels[i].tuningPos == tuningPos)
        {
            u8 station = sRadioChannels[i].station;

            // OPT frequency is shared: morning = Pokedex Show, else = OPT
            if (station == RADIO_STATION_POKEMON_TALK)
            {
                if (GetTimeOfDay() == TIME_MORNING)
                    station = RADIO_STATION_POKEDEX_SHOW;
            }

            if (!IsStationAvailable(station))
                return RADIO_STATION_NONE;

            return station;
        }
    }
    return RADIO_STATION_NONE;
}

static const u8 *GetStationName(u8 station)
{
    u32 i;
    if (station == RADIO_STATION_NONE)
        return sRadioText_NoStation;
    if (station == RADIO_STATION_HOENN_BROADCAST)
        return sRadioStationName_HoennBroadcast;
    if (station == RADIO_STATION_POKEDEX_SHOW)
        return sRadioStationName_PokedexShow;
    for (i = 0; i < ARRAY_COUNT(sRadioChannels); i++)
    {
        if (sRadioChannels[i].station == station)
            return sRadioChannels[i].name;
    }
    return sRadioText_NoStation;
}

static void PrintStationName(struct Pokenav_RadioGfx *gfx, u8 station)
{
    const u8 *name = GetStationName(station);
    u32 width = GetStringWidth(FONT_NORMAL, name, -1);
    u32 windowWidth = 19 * 8;

    FillWindowPixelBuffer(gfx->stationNameWindowId, PIXEL_FILL(0));
    AddTextPrinterParameterized3(gfx->stationNameWindowId, FONT_NORMAL,
        (windowWidth - width) / 2, 1, sStationNameTextColors, TEXT_SKIP_DRAW, name);
    CopyWindowToVram(gfx->stationNameWindowId, COPYWIN_FULL);
}

static void PrintRadioText(struct Pokenav_RadioGfx *gfx, const u8 *text)
{
    FillWindowPixelBuffer(gfx->radioTextWindowId, PIXEL_FILL(1));
    AddTextPrinterParameterized3(gfx->radioTextWindowId, FONT_NORMAL,
        2, RADIO_LINE_HEIGHT + 1, sRadioTextColors, TEXT_SKIP_DRAW, text);
    CopyWindowToVram(gfx->radioTextWindowId, COPYWIN_GFX);
}

static void ClearRadioText(struct Pokenav_RadioGfx *gfx)
{
    FillWindowPixelBuffer(gfx->radioTextWindowId, PIXEL_FILL(1));
    CopyWindowToVram(gfx->radioTextWindowId, COPYWIN_GFX);
}

static u32 HandleRadioInput(void)
{
    struct Pokenav_Radio *radio = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO);

    if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        radio->callback = GetExitRadioMenuId;
        return POKENAV_RADIO_FUNC_EXIT;
    }

    // Refresh text and track together if Pokemon Music is left open at midnight.
    // Poll once per second, after allowing B to close the radio normally.
    if (radio->currentStation == RADIO_STATION_POKEMON_MUSIC
        && ++radio->pokemonMusicDayTimer >= 60)
    {
        radio->pokemonMusicDayTimer = 0;
        if (radio->pokemonMusicDay != GetPokemonMusicDay())
            return POKENAV_RADIO_FUNC_TUNE;
    }

    if (radio->numLines > 0)
    {
        if (radio->scrollTimer > 0)
            radio->scrollTimer--;
        else
        {
            radio->scrollTimer = RADIO_SCROLL_DELAY;
            radio->currentLine++;
            if (radio->currentLine >= radio->numLines)
            {
                if (radio->currentStation == RADIO_STATION_POKEMON_TALK)
                {
                    GenerateOPTSegment(radio);
                    return POKENAV_RADIO_FUNC_SCROLL;
                }
                radio->currentLine = 0;
            }
            return POKENAV_RADIO_FUNC_SCROLL;
        }
    }

    if (JOY_HELD(DPAD_RIGHT) || JOY_HELD(DPAD_LEFT))
    {
        if (++radio->tuneDelay < 3)
            return POKENAV_RADIO_FUNC_NONE;
        radio->tuneDelay = 0;

        if (JOY_HELD(DPAD_RIGHT) && radio->tuningPos < RADIO_TUNING_MAX)
        {
            radio->tuningPos += RADIO_TUNING_STEP;
            radio->currentStation = FindStation(radio->tuningPos);
            return POKENAV_RADIO_FUNC_TUNE;
        }
        else if (JOY_HELD(DPAD_LEFT) && radio->tuningPos > RADIO_TUNING_MIN)
        {
            radio->tuningPos -= RADIO_TUNING_STEP;
            radio->currentStation = FindStation(radio->tuningPos);
            return POKENAV_RADIO_FUNC_TUNE;
        }
    }
    else
    {
        radio->tuneDelay = 0;
    }

    return POKENAV_RADIO_FUNC_NONE;
}

static u32 GetExitRadioMenuId(void)
{
    return POKENAV_MAIN_MENU_CURSOR_ON_RADIO;
}

bool32 OpenPokenavRadio(void)
{
    struct Pokenav_RadioGfx *gfx = AllocSubstruct(POKENAV_SUBSTRUCT_RADIO_GFX, sizeof(struct Pokenav_RadioGfx));
    if (!gfx)
        return FALSE;

    memset(gfx, 0, sizeof(*gfx));
    gfx->stationNameWindowId = WINDOW_NONE;
    gfx->radioTextWindowId = WINDOW_NONE;
    gfx->loopedTaskId = CreateLoopedTask(LoopedTask_OpenRadio, 1);
    gfx->isTaskActiveCB = GetCurrentRadioLoopedTaskActive;
    return TRUE;
}

void CreateRadioLoopedTask(s32 index)
{
    struct Pokenav_RadioGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO_GFX);
    gfx->loopedTaskId = CreateLoopedTask(sRadioLoopTaskFuncs[index], 1);
    gfx->isTaskActiveCB = GetCurrentRadioLoopedTaskActive;
}

bool32 IsRadioLoopedTaskActive(void)
{
    struct Pokenav_RadioGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO_GFX);
    return gfx->isTaskActiveCB();
}

void FreeRadioSubstruct2(void)
{
    struct Pokenav_RadioGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO_GFX);
    if (gfx->dialSprite)
        DestroySprite(gfx->dialSprite);
    FreeSpriteTilesByTag(GFXTAG_RADIO_DIAL);
    FreeSpritePaletteByTag(PALTAG_RADIO_DIAL);
    if (gfx->stationNameWindowId != WINDOW_NONE)
        RemoveWindow(gfx->stationNameWindowId);
    if (gfx->radioTextWindowId != WINDOW_NONE)
        RemoveWindow(gfx->radioTextWindowId);
    FreePokenavSubstruct(POKENAV_SUBSTRUCT_RADIO_GFX);
}

static bool32 GetCurrentRadioLoopedTaskActive(void)
{
    struct Pokenav_RadioGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO_GFX);
    return IsLoopedTaskActive(gfx->loopedTaskId);
}

static u32 LoopedTask_OpenRadio(s32 state)
{
    struct Pokenav_RadioGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO_GFX);
    switch (state)
    {
    case 0:
        InitBgTemplates(sRadioBgTemplates, ARRAY_COUNT(sRadioBgTemplates));
        ChangeBgX(2, 0x800, BG_COORD_SET);
        ChangeBgY(2, 0, BG_COORD_SET);
        DecompressAndCopyTileDataToVram(2, sRadioUI_Gfx, 0, 0, 0);
        SetBgTilemapBuffer(2, gfx->bgTilemapBuffer2);
        CopyToBgTilemapBuffer(2, sRadioUI_Tilemap, 0, 0);
        CopyBgTilemapBufferToVram(2);
        CopyPaletteIntoBufferUnfaded(sRadioUI_Pal, BG_PLTT_ID(2), sizeof(sRadioUI_Pal));
        return LT_INC_AND_PAUSE;
    case 1:
        if (FreeTempTileDataBuffersIfPossible())
            return LT_PAUSE;
        BgDmaFill(1, 0, 0, 1);
        SetBgTilemapBuffer(1, gfx->bgTilemapBuffer1);
        FillBgTilemapBufferRect_Palette0(1, 0x1000, 0, 0, 32, 20);
        CopyBgTilemapBufferToVram(1);
        return LT_INC_AND_PAUSE;
    case 2:
        if (FreeTempTileDataBuffersIfPossible())
            return LT_PAUSE;
        LoadCompressedSpriteSheet(&sRadioDialSpriteSheet);
        LoadSpritePalette(&sRadioDialSpritePalette);
        {
            u8 spriteId = CreateSprite(&sRadioDialSpriteTemplate, RADIO_DIAL_BASE_X + GetRadioTuningPos(), RADIO_DIAL_Y, 1);
            if (spriteId != MAX_SPRITES)
                gfx->dialSprite = &gSprites[spriteId];
        }
        gfx->stationNameWindowId = AddWindow(&sStationNameWindowTemplate);
        if (gfx->stationNameWindowId == WINDOW_NONE)
        {
            struct Pokenav_Radio *radio = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO);
            radio->callback = GetExitRadioMenuId;
            return LT_FINISH;
        }
        PutWindowTilemap(gfx->stationNameWindowId);
        PrintStationName(gfx, RADIO_STATION_NONE);
        gfx->radioTextWindowId = AddWindow(&sRadioTextWindowTemplate);
        if (gfx->radioTextWindowId == WINDOW_NONE)
        {
            struct Pokenav_Radio *radio = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO);
            radio->callback = GetExitRadioMenuId;
            return LT_FINISH;
        }
        LoadPalette(gStandardMenuPalette, BG_PLTT_ID(RADIO_TEXT_PALETTE), PLTT_SIZE_4BPP);
        LoadUserWindowBorderGfx(gfx->radioTextWindowId, RADIO_FRAME_BASE_TILE, BG_PLTT_ID(RADIO_FRAME_PALETTE));
        DrawStdFrameWithCustomTileAndPalette(gfx->radioTextWindowId, FALSE, RADIO_FRAME_BASE_TILE, RADIO_FRAME_PALETTE);
        FillWindowPixelBuffer(gfx->radioTextWindowId, PIXEL_FILL(1));
        PutWindowTilemap(gfx->radioTextWindowId);
        CopyWindowToVram(gfx->radioTextWindowId, COPYWIN_FULL);
        CopyBgTilemapBufferToVram(1);
        ShowBg(0);
        ShowBg(1);
        ShowBg(2);
        PokenavFadeScreen(POKENAV_FADE_FROM_BLACK);
        return LT_INC_AND_PAUSE;
    case 3:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        LoopedTask_TuneRadio(0);
        break;
    }
    return LT_FINISH;
}

static u32 LoopedTask_TuneRadio(s32 state)
{
    struct Pokenav_RadioGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO_GFX);
    struct Pokenav_Radio *radio = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO);

    if (gfx->dialSprite != NULL)
        gfx->dialSprite->x = RADIO_DIAL_BASE_X + radio->tuningPos;
    PrintStationName(gfx, radio->currentStation);
    GenerateStationContent(radio, radio->currentStation);

    {
        u16 music;
        if (radio->currentStation != RADIO_STATION_NONE)
        {
            music = sRadioStationMusic[radio->currentStation];
            if (radio->currentStation == RADIO_STATION_POKEMON_MUSIC)
            {
                music = GetDailyPokemonMusic();
            }
            else if (radio->currentStation == RADIO_STATION_LETS_ALL_SING)
            {
                music = MUS_HG_RADIO_LULLABY;
            }
            else if (radio->currentStation == RADIO_STATION_HOENN_SOUND)
            {
                music = sHoennSoundSongs[Random() % NUM_HOENN_SOUND_SONGS];
            }
            else if (radio->currentStation == RADIO_STATION_JOHTO_SOUND)
            {
                music = sJohtoSoundSongs[Random() % ARRAY_COUNT(sJohtoSoundSongs)];
            }
        }
        else
        {
            music = 0;
        }
        if (music != radio->currentMusic)
        {
            if (music != 0)
                PlayNewMapMusic(music);
            else
                StopMapMusic();
            radio->currentMusic = music;
        }
    }

    if (radio->numLines > 0)
    {
        PrintRadioText(gfx, radio->lines[0]);
        radio->needsScroll = TRUE;
    }
    else
    {
        ClearRadioText(gfx);
    }

    return LT_FINISH;
}

static u32 LoopedTask_ScrollRadio(s32 state)
{
    struct Pokenav_RadioGfx *gfx = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO_GFX);
    struct Pokenav_Radio *radio = GetSubstructPtr(POKENAV_SUBSTRUCT_RADIO);

    // A show left open across midnight must not teach yesterday's password.
    if (radio->currentStation == RADIO_STATION_BUENAS_PASSWORD
     && radio->buenaBroadcastDay != BuenaPassword_GetCurrentDay())
    {
        GenerateStationContent(radio, RADIO_STATION_BUENAS_PASSWORD);
        PrintRadioText(gfx, radio->lines[0]);
        radio->needsScroll = TRUE;
        return LT_FINISH;
    }

    if (!radio->needsScroll)
    {
        FillWindowPixelBuffer(gfx->radioTextWindowId, PIXEL_FILL(1));
        radio->needsScroll = TRUE;
    }
    else
    {
        ScrollWindow(gfx->radioTextWindowId, 0, RADIO_LINE_HEIGHT, PIXEL_FILL(1));
    }
    AddTextPrinterParameterized3(gfx->radioTextWindowId, FONT_NORMAL,
        2, RADIO_LINE_HEIGHT + 1, sRadioTextColors, TEXT_SKIP_DRAW,
        radio->lines[radio->currentLine]);
    BuenaPassword_RecordHeard(radio);
    CopyWindowToVram(gfx->radioTextWindowId, COPYWIN_GFX);
    return LT_FINISH;
}

static u32 LoopedTask_ExitRadio(s32 state)
{
    switch (state)
    {
    case 0:
        PokenavFadeScreen(POKENAV_FADE_TO_BLACK);
        return LT_INC_AND_PAUSE;
    case 1:
        if (IsPaletteFadeActive())
            return LT_PAUSE;
        ShowBg(0);
        SetLeftHeaderSpritesInvisibility();
        SlideMenuHeaderDown();
        return LT_INC_AND_PAUSE;
    case 2:
        if (MainMenuLoopedTaskIsBusy())
            return LT_PAUSE;
        HideBg(1);
        HideBg(2);
        HideBg(3);
        return LT_INC_AND_PAUSE;
    }
    return LT_FINISH;
}

#else
u16 BuenaPassword_PrepareQuiz(void) { return BUENA_QUIZ_NEED_RADIO; }
u16 BuenaPassword_CheckAnswer(void) { return BUENA_ANSWER_EXPIRED; }
u16 BuenaPassword_GivePrize(void) { return BUENA_PRIZE_NOT_ELIGIBLE; }
#endif // IS_FRLG
