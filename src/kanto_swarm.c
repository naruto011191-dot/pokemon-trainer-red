// Trainer Red: one real, deterministic daily Kanto swarm, shared by all readers.
#include "global.h"
#include "vs_seeker.h"
#include "kanto_swarm.h"
#include "item.h"
#include "overworld.h"
#include "rtc.h"
#include "constants/items.h"

#if IS_FRLG
struct KantoSwarmCandidate
{
    enum Species species;
    u8 minLevel;
    u8 maxLevel;
};

struct KantoSwarmRoute
{
    u8 mapGroup;
    u8 mapNum;
    struct KantoSwarmCandidate candidates[4];
};

#include "data/kanto_swarm_routes.h"

// Only the report latch lives in RAM. It is separate from gift counters and saves.
static EWRAM_DATA bool8 sSwarmNewsReported = FALSE;
static EWRAM_DATA s16 sSwarmNewsDay = 0;
static EWRAM_DATA u32 sSwarmNewsTrainerId = 0;

static u32 SwarmTrainerId(void)
{
    const u8 *id = gSaveBlock2Ptr->playerTrainerId;
    return (u32)id[0] | ((u32)id[1] << 8) | ((u32)id[2] << 16) | ((u32)id[3] << 24);
}

static u32 SwarmMix(u32 value)
{
    value ^= value >> 16;
    value *= 0x7FEB352D;
    value ^= value >> 15;
    value *= 0x846CA68B;
    return value ^ (value >> 16);
}
#endif

bool32 KantoSwarm_GetEvent(struct KantoSwarmEvent *event)
{
#if IS_FRLG
    u32 seed;
    const struct KantoSwarmRoute *route;
    const struct KantoSwarmCandidate *candidate;
    if (!IsVsSeekerEnabled())
        return FALSE;
    RtcCalcLocalTime();
    // No Random() calls and no changes to SaveBlocks or daily gift state.
    // The trainer ID keeps new games distinct; RTC local date survives reloads.
    seed = SwarmMix(SwarmTrainerId() ^ ((u32)(u16)gLocalTime.days * 0x9E3779B9) ^ 0x4B414E54);
    route = &sKantoSwarmRoutes[seed % ARRAY_COUNT(sKantoSwarmRoutes)];
    candidate = &route->candidates[SwarmMix(seed ^ 0x53574152) % 4];
    event->species = candidate->species;
    event->mapGroup = route->mapGroup;
    event->mapNum = route->mapNum;
    event->minLevel = candidate->minLevel;
    event->maxLevel = candidate->maxLevel;
    return TRUE;
#else
    return FALSE;
#endif
}

bool32 KantoSwarm_IsHere(void)
{
    struct KantoSwarmEvent event;
    return KantoSwarm_GetEvent(&event)
        && event.mapGroup == gSaveBlock1Ptr->location.mapGroup
        && event.mapNum == gSaveBlock1Ptr->location.mapNum;
}

bool32 KantoSwarm_IsSpeciesHere(enum Species species)
{
    struct KantoSwarmEvent event;
    return KantoSwarm_GetEvent(&event)
        && event.mapGroup == gSaveBlock1Ptr->location.mapGroup
        && event.mapNum == gSaveBlock1Ptr->location.mapNum
        && event.species == species;
}

bool32 KantoSwarm_ContactHasNews(mapsec_u16_t section)
{
#if IS_FRLG
    struct KantoSwarmEvent event;
    const struct MapHeader *header;
    if (!KantoSwarm_GetEvent(&event))
        return FALSE;
    if (sSwarmNewsReported && sSwarmNewsDay == gLocalTime.days
        && sSwarmNewsTrainerId == SwarmTrainerId())
        return FALSE;
    header = Overworld_GetMapHeaderByGroupAndId(event.mapGroup, event.mapNum);
    return header->regionMapSectionId == section;
#else
    return FALSE;
#endif
}

void KantoSwarm_MarkNewsReported(void)
{
#if IS_FRLG
    RtcCalcLocalTime();
    sSwarmNewsDay = gLocalTime.days;
    sSwarmNewsTrainerId = SwarmTrainerId();
    sSwarmNewsReported = TRUE;
#endif
}
