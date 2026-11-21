#ifndef GUARD_COLOSSEUM_CHALLENGER_H
#define GUARD_COLOSSEUM_CHALLENGER_H

void Colosseum_SelectChallenger(void);
void Colosseum_PrepareBattle(void);

void ColosseumRewards_AddWin(void);
u16 ColosseumRewards_HasPending(void);
u16 ColosseumRewards_PrepareItem(void);
u16 ColosseumRewards_RollItem(void);
void ColosseumRewards_Consume(void);

#endif // GUARD_COLOSSEUM_CHALLENGER_H
