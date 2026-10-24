#include "global.h"
#include "call_gifts.h"
#include "call_friendship.h"
#include "event_data.h"
#include "item.h"
#include "random.h"
#include "constants/call_gifts.h"

#if IS_FRLG
// Three FIFO slots, four saved event flags each. 0 = empty, 1..9 = pool entry.
// No extra save fields, event variables, or rematch flags are used.
#define CALL_GIFT_CAPACITY 3
#define CALL_GIFT_BITS_PER_SLOT 4
#define CALL_GIFT_FLAGS_START FLAG_CALL_GIFT_BIT_00

static const enum Item sCallGiftItems[] =
{
    ITEM_HYPER_POTION,
    ITEM_FULL_HEAL,
    ITEM_REVIVE,
    ITEM_RARE_CANDY,
    ITEM_DUSK_BALL,
    ITEM_LURE_BALL,
    ITEM_FRIEND_BALL,
    ITEM_LEVEL_BALL,
    ITEM_SUPER_REPEL,
};

static u32 ReadGiftSlot(u32 slot)
{
    u32 bit, value = 0;
    for (bit = 0; bit < CALL_GIFT_BITS_PER_SLOT; bit++)
        if (FlagGet(CALL_GIFT_FLAGS_START + slot * CALL_GIFT_BITS_PER_SLOT + bit))
            value |= 1u << bit;
    return value <= ARRAY_COUNT(sCallGiftItems) ? value : 0;
}

static void WriteGiftSlot(u32 slot, u32 value)
{
    u32 bit;
    for (bit = 0; bit < CALL_GIFT_BITS_PER_SLOT; bit++)
    {
        u16 flag = CALL_GIFT_FLAGS_START + slot * CALL_GIFT_BITS_PER_SLOT + bit;
        if (value & (1u << bit))
            FlagSet(flag);
        else
            FlagClear(flag);
    }
}

// Also run before each Mart's objects are spawned, including old saves.
void CallGifts_UpdateVisibility(void)
{
    if (ReadGiftSlot(0) == 0)
        FlagSet(FLAG_HIDE_CALL_GIFT_DELIVERYMAN);
    else
        FlagClear(FLAG_HIDE_CALL_GIFT_DELIVERYMAN);
}

bool32 CallGifts_TrySend(u32 rematchIdx)
{
    u32 slot, roll;
    for (slot = 0; slot < CALL_GIFT_CAPACITY; slot++)
        if (ReadGiftSlot(slot) == 0)
            break;
    if (slot == CALL_GIFT_CAPACITY)
        return FALSE;

    // Uniform 0..99 roll for the caller's 25/50/75/100 percent gift chance.
    do
    {
        roll = Random();
    } while (roll >= 65500u);
    if (roll % 100 >= CallFriendship_GetGiftChance(rematchIdx))
        return FALSE;

    // Rejection sampling gives each of the nine items the same probability.
    do
    {
        roll = Random();
    } while (roll >= 65536u - 65536u % ARRAY_COUNT(sCallGiftItems));
    WriteGiftSlot(slot, 1 + roll % ARRAY_COUNT(sCallGiftItems));
    CallFriendship_OnGiftSent(rematchIdx);
    CallGifts_UpdateVisibility();
    return TRUE;
}

u16 CallGifts_Claim(void)
{
    u32 slot, value = ReadGiftSlot(0);
    enum Item item;
    if (value == 0)
        return CALL_GIFT_EMPTY;
    item = sCallGiftItems[value - 1];
    if (!AddBagItem(item, 1))
        return CALL_GIFT_BAG_FULL;

    // Consume only after the item has successfully entered the Bag.
    for (slot = 0; slot + 1 < CALL_GIFT_CAPACITY; slot++)
        WriteGiftSlot(slot, ReadGiftSlot(slot + 1));
    WriteGiftSlot(CALL_GIFT_CAPACITY - 1, 0);
    CallGifts_UpdateVisibility();
    gSpecialVar_0x8000 = item;
    return CALL_GIFT_RECEIVED;
}
#else
void CallGifts_UpdateVisibility(void)
{
}

bool32 CallGifts_TrySend(u32 rematchIdx)
{
    return FALSE;
}

u16 CallGifts_Claim(void)
{
    return CALL_GIFT_EMPTY;
}
#endif
