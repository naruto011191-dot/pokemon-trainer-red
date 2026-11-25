#include "global.h"
#include "call_friendship.h"
#include "event_data.h"
#include "rtc.h"
#include "constants/rematches.h"

#if IS_FRLG
#define CALL_BOND_FLAGS_START FLAG_CALL_BOND_BIT_00
#define CALL_BOND_FIRST_BLOCK_BITS 92
#define CALL_BOND_BITS 105
#define CALL_BOND_FLAG_SLOTS 9
#define CALL_BOND_CALLS_PER_WINDOW 15
#define CALL_BOND_CALLS_PER_CONTACT 3
#define CALL_BOND_CONTACT_BITS 7
#define CALL_BOND_SLOT_GIFT_SENT (1 << CALL_BOND_CONTACT_BITS)
#define CALL_BOND_SLOT_CONTACT_MASK (CALL_BOND_SLOT_GIFT_SENT - 1)
#define CALL_BOND_GIFT_SENT_BITS 63
#define CALL_BOND_STARTED_BIT 72
#define CALL_BOND_TIMESTAMP_BIT 73
#define CALL_BOND_WINDOW_SECONDS (24 * 60 * 60)

STATIC_ASSERT(FLAG_0x36B < DAILY_FLAGS_START, CallBond_NineCallsOutsideDailyReset);
STATIC_ASSERT(FLAG_0x36A - FLAG_0x362 == 8, CallBond_ExtraBitsContiguous);
STATIC_ASSERT(ARRAY_COUNT(((struct SaveBlock1 *)0)->callBondExtraCalls)
           == CALL_BOND_CALLS_PER_WINDOW - CALL_BOND_FLAG_SLOTS, CallBond_ExtraSlotsFit);

STATIC_ASSERT(REMATCH_TABLE_ENTRIES < 128, CallBond_ContactsFitInSevenBits);
STATIC_ASSERT(FLAG_CALL_BOND_BIT_91 < DAILY_FLAGS_START
           && FLAG_CALL_BOND_BIT_95 < DAILY_FLAGS_START
           && FLAG_CALL_BOND_THREE_CALLS_FORMAT < DAILY_FLAGS_START, CallBond_OutsideDailyReset);
STATIC_ASSERT(FLAG_CALL_BOND_BIT_91 < FLAG_SET_WALL_CLOCK
           && FLAG_CALL_BOND_BIT_92 > FLAG_SET_WALL_CLOCK, CallBond_PreservesWallClock);

// Nine contact IDs (index + 1), nine gift-sent bits, the window state,
// and an RTC timestamp use existing saved flags. The six extra call records
// use previously reserved SaveBlock1 bytes.
// Skip FLAG_SET_WALL_CLOCK (0x35C); none of these bits belong to
// DAILY_FLAGS_START..DAILY_FLAGS_END, which ClearDailyFlags clears in bulk.
static u16 GetBondFlag(u32 offset)
{
    if (offset >= 96)
        return FLAG_0x362 + offset - 96;
    if (offset < CALL_BOND_FIRST_BLOCK_BITS)
        return CALL_BOND_FLAGS_START + offset;
    return FLAG_CALL_BOND_BIT_92 + offset - CALL_BOND_FIRST_BLOCK_BITS;
}

static u32 ReadBondBits(u32 offset, u32 width)
{
    u32 bit, value = 0;
    for (bit = 0; bit < width; bit++)
        if (FlagGet(GetBondFlag(offset + bit)))
            value |= 1u << bit;
    return value;
}

static void WriteBondBits(u32 offset, u32 width, u32 value)
{
    u32 bit;
    for (bit = 0; bit < width; bit++)
    {
        u16 flag = GetBondFlag(offset + bit);
        if (value & (1u << bit))
            FlagSet(flag);
        else
            FlagClear(flag);
    }
}

static void ClearBondWindow(void)
{
    u32 bit;
    for (bit = 0; bit < CALL_BOND_BITS; bit++)
        FlagClear(GetBondFlag(bit));
    memset(gSaveBlock1Ptr->callBondExtraCalls, 0, sizeof(gSaveBlock1Ptr->callBondExtraCalls));
}

static void EnsureBondFormat(void)
{
    static const u8 extraFormat[4] = { 'B', 'N', 'D', 15 };

    if (!FlagGet(FLAG_0x36B))
    {
        // Upgrade the three-call layout to nine calls with per-slot gift state.
        // Renew the allowance once on upgrade; pending gifts stay untouched.
        ClearBondWindow();
        FlagSet(FLAG_0x36B);
    }
    if (memcmp(gSaveBlock1Ptr->callBondExtraFormat, extraFormat, sizeof(extraFormat)) != 0)
    {
        memset(gSaveBlock1Ptr->callBondExtraCalls, 0, sizeof(gSaveBlock1Ptr->callBondExtraCalls));
        memcpy(gSaveBlock1Ptr->callBondExtraFormat, extraFormat, sizeof(extraFormat));
    }
}

static u32 GetBondRtcSeconds(void)
{
    struct SiiRtcInfo rtc;
    RtcGetInfo(&rtc);
    // Read the actual date and decode RTC BCD fields, without the player's
    // local clock offset. Also works with this project's fake RTC setting.
    return (u32)RtcGetDayCount(&rtc) * 86400u
        + ConvertBcdToBinary(rtc.hour) * 3600u
        + ConvertBcdToBinary(rtc.minute) * 60u
        + ConvertBcdToBinary(rtc.second);
}

static bool32 RefreshBondWindow(u32 now)
{
    u32 started;
    EnsureBondFormat();
    if (!ReadBondBits(CALL_BOND_STARTED_BIT, 1))
        return FALSE;
    started = ReadBondBits(CALL_BOND_TIMESTAMP_BIT, 32);
    // A backwards clock adjustment starts a fresh window as well.
    if (now < started || now - started >= CALL_BOND_WINDOW_SECONDS)
    {
        ClearBondWindow();
        return FALSE;
    }
    return TRUE;
}

static u8 ReadCallSlot(u32 slot)
{
    if (slot >= CALL_BOND_FLAG_SLOTS)
        return gSaveBlock1Ptr->callBondExtraCalls[slot - CALL_BOND_FLAG_SLOTS];

    return ReadBondBits(slot * CALL_BOND_CONTACT_BITS, CALL_BOND_CONTACT_BITS)
         | (ReadBondBits(CALL_BOND_GIFT_SENT_BITS + slot, 1) << CALL_BOND_CONTACT_BITS);
}

static void WriteCallSlot(u32 slot, u8 value)
{
    if (slot >= CALL_BOND_FLAG_SLOTS)
        gSaveBlock1Ptr->callBondExtraCalls[slot - CALL_BOND_FLAG_SLOTS] = value;
    else
    {
        WriteBondBits(slot * CALL_BOND_CONTACT_BITS, CALL_BOND_CONTACT_BITS, value & CALL_BOND_SLOT_CONTACT_MASK);
        WriteBondBits(CALL_BOND_GIFT_SENT_BITS + slot, 1, value >> CALL_BOND_CONTACT_BITS);
    }
}

static u32 CountCallsToContact(u32 rematchIdx)
{
    u32 slot, count = 0;
    for (slot = 0; slot < CALL_BOND_CALLS_PER_WINDOW; slot++)
        if ((ReadCallSlot(slot) & CALL_BOND_SLOT_CONTACT_MASK) == rematchIdx + 1)
            count++;
    return count;
}

static bool32 ContactHasSentGift(u32 rematchIdx)
{
    u32 slot;
    for (slot = 0; slot < CALL_BOND_CALLS_PER_WINDOW; slot++)
        if (ReadCallSlot(slot) == ((rematchIdx + 1) | CALL_BOND_SLOT_GIFT_SENT))
            return TRUE;
    return FALSE;
}

// One transferable callback preference, stored separately from the daily gifts.
// Zero means none; otherwise store rematch index + 1 in seven unused flags.
#define CALL_BACK_FLAGS_START FLAG_0x36C
#define CALL_BACK_BITS 7
STATIC_ASSERT(FLAG_0x372 - CALL_BACK_FLAGS_START == CALL_BACK_BITS - 1, CallBack_Contiguous);
STATIC_ASSERT(FLAG_0x372 < DAILY_FLAGS_START, CallBack_OutsideDailyReset);
STATIC_ASSERT(CALL_BACK_FLAGS_START > FLAG_0x36B, CallBack_OutsideGiftAllowance);

static void SetCallbackContact(u32 encodedContact)
{
    u32 bit;
    for (bit = 0; bit < CALL_BACK_BITS; bit++)
    {
        if (encodedContact & (1u << bit))
            FlagSet(CALL_BACK_FLAGS_START + bit);
        else
            FlagClear(CALL_BACK_FLAGS_START + bit);
    }
}

u32 CallFriendship_GetCallbackContact(void)
{
    u32 bit, encodedContact = 0;
    for (bit = 0; bit < CALL_BACK_BITS; bit++)
        if (FlagGet(CALL_BACK_FLAGS_START + bit))
            encodedContact |= 1u << bit;
    if (encodedContact == 0 || encodedContact > REMATCH_TABLE_ENTRIES)
        return REMATCH_TABLE_ENTRIES;
    return encodedContact - 1;
}

void CallFriendship_OnIncomingCall(u32 rematchIdx)
{
    if (rematchIdx < REMATCH_TABLE_ENTRIES
     && CallFriendship_GetCallbackContact() == rematchIdx)
        SetCallbackContact(0);
}

void CallFriendship_RecordOutgoing(u32 rematchIdx)
{
    u32 slot, now;
    if (rematchIdx >= REMATCH_TABLE_ENTRIES)
        return;
    SetCallbackContact(rematchIdx + 1);
    now = GetBondRtcSeconds();
    if (!RefreshBondWindow(now))
    {
        ClearBondWindow();
        WriteBondBits(CALL_BOND_TIMESTAMP_BIT, 32, now);
        WriteBondBits(CALL_BOND_STARTED_BIT, 1, TRUE);
    }
    // A sender stays at 25% until this window expires. Calls to a sender
    // or to a contact already at 100% do not spend another useful call.
    if (ContactHasSentGift(rematchIdx)
     || CountCallsToContact(rematchIdx) >= CALL_BOND_CALLS_PER_CONTACT)
        return;
    for (slot = 0; slot < CALL_BOND_CALLS_PER_WINDOW; slot++)
    {
        if (ReadCallSlot(slot) == 0)
        {
            WriteCallSlot(slot, rematchIdx + 1);
            return;
        }
    }
}

u32 CallFriendship_GetGiftChance(u32 rematchIdx)
{
    u32 count;
    if (rematchIdx >= REMATCH_TABLE_ENTRIES || !RefreshBondWindow(GetBondRtcSeconds())
     || ContactHasSentGift(rematchIdx))
        return 25;
    count = CountCallsToContact(rematchIdx);
    if (count > CALL_BOND_CALLS_PER_CONTACT)
        count = CALL_BOND_CALLS_PER_CONTACT;
    return 25 + 25 * count;
}
// Run only after the gift has actually entered the shared delivery queue.
// Retain the call records so sending a gift never refunds the daily allowance.
void CallFriendship_OnGiftSent(u32 rematchIdx)
{
    u32 slot;
    if (rematchIdx >= REMATCH_TABLE_ENTRIES || !RefreshBondWindow(GetBondRtcSeconds()))
        return;
    for (slot = 0; slot < CALL_BOND_CALLS_PER_WINDOW; slot++)
        if (ReadCallSlot(slot) == rematchIdx + 1)
            WriteCallSlot(slot, (rematchIdx + 1) | CALL_BOND_SLOT_GIFT_SENT);
}
#else
u32 CallFriendship_GetCallbackContact(void)
{
    return REMATCH_TABLE_ENTRIES;
}

void CallFriendship_OnIncomingCall(u32 rematchIdx)
{
}

void CallFriendship_OnGiftSent(u32 rematchIdx)
{
}

void CallFriendship_RecordOutgoing(u32 rematchIdx)
{
}

u32 CallFriendship_GetGiftChance(u32 rematchIdx)
{
    return 25;
}
#endif
