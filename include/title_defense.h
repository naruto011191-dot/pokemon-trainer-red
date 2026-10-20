#ifndef GUARD_TITLE_DEFENSE_H
#define GUARD_TITLE_DEFENSE_H

void TitleDefense_SelectChallenger(void);
void TitleDefense_ShowIntro(void);
void TitleDefense_PrepareBattle(void);
void TitleDefense_ShowFarewell(void);
void TitleDefense_IncrementWins(void);

void FrontCityGym_SelectChallenger(void);
void FrontCityGym_PrepareBattle(void);

void TrainerFanClub_RecordLocalBattle(bool8 frontCity, u8 outcome);
void TitleDefense_FinishFanClubBattle(void);

u32 TitleDefense_GetBattleRecord(bool8 frontCity);
void TitleDefense_RecordBattleResult(bool8 frontCity, u8 outcome);

#endif // GUARD_TITLE_DEFENSE_H
