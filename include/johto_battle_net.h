#ifndef GUARD_JOHTO_BATTLE_NET_H
#define GUARD_JOHTO_BATTLE_NET_H

enum
{
    JOHTO_BATTLE_NET_TYPE,
    JOHTO_BATTLE_NET_LEADER,
};

bool32 IsJohtoBattleNetBattle(void);
bool32 HasJohtoBattleNetAccess(void);

#endif
