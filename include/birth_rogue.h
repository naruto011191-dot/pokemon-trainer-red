#ifndef GUARD_BIRTH_ROGUE_H
#define GUARD_BIRTH_ROGUE_H

bool32 BirthRogue_CanMeetCelio(void);
enum Species BirthRogue_GetVisibleSpecies(void);
void BirthRogue_RefreshDaily(void);
void BirthRogue_PrepareMap(void);
void BirthRogue_RefreshOnField(void);
void BirthRogue_TryUnlock(void);
u16 BirthRogue_GetRewardPending(void);
u16 BirthRogue_GetActiveSpecies(void);
u16 BirthRogue_StartBattle(void);
void BirthRogue_RecordVictory(void);
void BirthRogue_RecordRewardClaim(void);

#endif
