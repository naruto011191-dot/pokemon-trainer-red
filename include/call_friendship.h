#ifndef GUARD_CALL_FRIENDSHIP_H
#define GUARD_CALL_FRIENDSHIP_H

// Only a connected outgoing trainer conversation earns a bonus.
void CallFriendship_RecordOutgoing(u32 rematchIdx);
u32 CallFriendship_GetGiftChance(u32 rematchIdx);
void CallFriendship_OnGiftSent(u32 rematchIdx);

// Callback preference has no daily limit and is consumed by this caller only.
u32 CallFriendship_GetCallbackContact(void);
void CallFriendship_OnIncomingCall(u32 rematchIdx);

#endif
