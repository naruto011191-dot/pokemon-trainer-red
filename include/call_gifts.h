#ifndef GUARD_CALL_GIFTS_H
#define GUARD_CALL_GIFTS_H

// Called once when a spontaneous incoming conversation is prepared.
bool32 CallGifts_TrySend(u32 rematchIdx);
u16 CallGifts_Claim(void);
void CallGifts_UpdateVisibility(void);

#endif
