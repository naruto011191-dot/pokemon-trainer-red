#ifndef GUARD_KANTO_SWARM_H
#define GUARD_KANTO_SWARM_H

struct KantoSwarmEvent
{
    enum Species species;
    u8 mapGroup;
    u8 mapNum;
    u8 minLevel;
    u8 maxLevel;
};

bool32 KantoSwarm_GetEvent(struct KantoSwarmEvent *event);
bool32 KantoSwarm_IsHere(void);
bool32 KantoSwarm_IsSpeciesHere(enum Species species);
bool32 KantoSwarm_ContactHasNews(mapsec_u16_t section);
void KantoSwarm_MarkNewsReported(void);

#endif
