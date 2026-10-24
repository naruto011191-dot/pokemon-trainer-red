#include "global.h"
#include "call_friendship.h"
#include "event_data.h"
#include "rtc.h"
#include "constants/rematches.h"

#if IS_FRLG
#define CALL_BOND_FLAGS_START FLAG_CALL_BOND_BIT_00
#define CALL_BOND_FIRST_BLOCK_BITS 92
#define CALL_BOND_BITS 96
#define CALL_BOND_CALLS_PER_WINDOW 3
#define CALL_BOND_CALLS_PER_CONTACT 3
#define CALL_BOND_CONTACT_BITS 7
#define CALL_BOND_GIFT_SENT_BITS 21
#define CALL_BOND_STARTED_BIT 63
#define CALL_BOND_TIMESTAMP_BIT 64
#define CALL_BOND_WINDOW_SECONDS (24 * 60 * 60)

STATIC_ASSERT(REMATCH_TABLE_ENTRIES < 128, CallBond_ContactsFitInSevenBits);
STATIC_ASSERT(FLAG_CALL_BOND_BIT_91 < DAILY_FLAGS_START
           && FLAG_CALL_BOND_BIT_95 < DAILY_FLAGS_START
           && FLAG_CALL_BOND_THREE_CALLS_FORMAT < DAILY_FLAGS_START, CallBond_OutsideDailyReset);
STATIC_ASSERT(FLAG_CALL_BOND_BIT_91 < FLAG_SET_WALL_CLOCK
           && FLAG_CALL_BOND_BIT_92 > FLAG_SET_WALL_CLOCK, CallBond_PreservesWallClock);

// Three contact IDs (index + 1), three gift-sent bits, the window state,
// and an RTC timestamp use existing saved flags. A format bit handles upgrades.
// No SaveBlock or event variable changes.
// Skip FLAG_SET_WALL_CLOCK (0x35C); none of these bits belong to
// DAILY_FLAGS_START..DAILY_FLAGS_END, which ClearDailyFlags clears in bulk.
static u16 GetBondFlag(u32 offset)
{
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
}

static void EnsureBondFormat(void)
{
    if (!FlagGet(FLAG_CALL_BOND_THREE_CALLS_FORMAT))
    {
        // The previous nine-call log used the new gift-sent bit positions.
        // Renew the allowance once on upgrade; pending gifts stay untouched.
        ClearBondWindow();
        FlagSet(FLAG_CALL_BOND_THREE_CALLS_FORMAT);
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

static u32 CountCallsToContact(u32 rematchIdx)
{
    u32 slot, count = 0;
    for (slot = 0; slot < CALL_BOND_CALLS_PER_WINDOW; slot++)
        if (ReadBondBits(slot * CALL_BOND_CONTACT_BITS, CALL_BOND_CONTACT_BITS) == rematchIdx + 1)
            count++;
    return count;
}

static bool32 ContactHasSentGift(u32 rematchIdx)
{
    u32 slot;
    for (slot = 0; slot < CALL_BOND_CALLS_PER_WINDOW; slot++)
        if (ReadBondBits(slot * CALL_BOND_CONTACT_BITS, CALL_BOND_CONTACT_BITS) == rematchIdx + 1
         && ReadBondBits(CALL_BOND_GIFT_SENT_BITS + slot, 1))
            return TRUE;
    return FALSE;
}

void CallFriendship_RecordOutgoing(u32 rematchIdx)
{
    u32 slot, now;
    if (rematchIdx >= REMATCH_TABLE_ENTRIES)
        return;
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
        if (ReadBondBits(slot * CALL_BOND_CONTACT_BITS, CALL_BOND_CONTACT_BITS) == 0)
        {
            WriteBondBits(slot * CALL_BOND_CONTACT_BITS, CALL_BOND_CONTACT_BITS, rematchIdx + 1);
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
        if (ReadBondBits(slot * CALL_BOND_CONTACT_BITS, CALL_BOND_CONTACT_BITS) == rematchIdx + 1)
            WriteBondBits(CALL_BOND_GIFT_SENT_BITS + slot, 1, TRUE);
}
#else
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
