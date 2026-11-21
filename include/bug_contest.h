#ifndef GUARD_BUG_CONTEST_H
#define GUARD_BUG_CONTEST_H

#include "global.h"

bool32 IsBugContestActive(void);
bool32 BugContestCheckFinish(void);
void BugContestRecordBattle(void);
void BugContestRetire(void);

#endif
