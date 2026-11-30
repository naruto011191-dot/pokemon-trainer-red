#include "global.h"
#include "call_gifts.h"
#include "call_friendship.h"
#include "battle_setup.h"
#include "data.h"
#include "event_data.h"
#include "item.h"
#include "random.h"
#include "mail.h"
#include "string_util.h"
#include "constants/characters.h"
#include "constants/easy_chat.h"
#include "constants/call_gifts.h"

#if IS_FRLG
// Three FIFO slots, four saved event flags each. 0 = empty, 1..9 = pool entry.
// Sender indices travel in a parallel queue in the existing SaveBlock1 padding.
#define CALL_GIFT_CAPACITY 3
#define CALL_GIFT_BITS_PER_SLOT 4
#define CALL_GIFT_FLAGS_START FLAG_CALL_GIFT_BIT_00
#define CALL_GIFT_KNOWN_SENDER 0x80

STATIC_ASSERT(REMATCH_TABLE_ENTRIES < CALL_GIFT_KNOWN_SENDER, CallGiftSenderFits);
STATIC_ASSERT(ARRAY_COUNT(((struct SaveBlock1 *)0)->callGiftSenders) == CALL_GIFT_CAPACITY, CallGiftQueueFits);
STATIC_ASSERT(offsetof(struct SaveBlock1, playerParty) ==
              offsetof(struct SaveBlock1, playerPartyCount) + 4, CallGiftSendersFitInPadding);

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

// Real, written Mail: retained in the native PC mailbox, not blank Bag paper.
static const enum Item sCallGiftMailItems[] = {
    ITEM_ORANGE_MAIL, ITEM_HARBOR_MAIL, ITEM_GLITTER_MAIL, ITEM_MECH_MAIL,
    ITEM_WOOD_MAIL, ITEM_WAVE_MAIL, ITEM_BEAD_MAIL, ITEM_SHADOW_MAIL,
    ITEM_TROPIC_MAIL, ITEM_DREAM_MAIL, ITEM_FAB_MAIL, ITEM_RETRO_MAIL,
};
static const u16 sCallGiftMailWords[][MAIL_WORDS_COUNT] = {
    {EC_WORD_HERE, EC_WORD_IS, EC_WORD_AN, EC_WORD_ITEM,
     EC_WORD_FOR, EC_WORD_YOU, EC_WORD_ENJOY, EC_WORD_IT, EC_WORD_EXCL},
    {EC_WORD_LET_S, EC_WORD_BATTLE, EC_WORD_SOMETIME, EC_WORD_EXCL,
     EC_WORD_TAKE, EC_WORD_CARE, EC_WORD_MY, EC_WORD_FRIEND, EC_WORD_EXCL},
    {EC_WORD_THANK_YOU, EC_WORD_MY, EC_WORD_FRIEND, EC_WORD_EXCL,
     EC_WORD_PLEASE, EC_WORD_TAKE, EC_WORD_CARE, EC_WORD_EXCL, EC_EMPTY_WORD},
};
static const u8 sCallGiftMailSender[] = _("FRIEND");

static const u16 sJohtoCallGiftMailWords[][MAIL_WORDS_COUNT] = {
    [REMATCH_ROUTE34_SAMUEL - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_LET_S, EC_WORD_RUN, EC_WORD_TOGETHER, EC_WORD_TOMORROW, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
    [REMATCH_ROUTE34_BRANDON - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_THANK_YOU, EC_WORD_MY, EC_WORD_FRIEND, EC_WORD_EXCL, EC_WORD_TAKE, EC_WORD_CARE, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD},
    [REMATCH_ROUTE34_TODD - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_LET_S, EC_WORD_WALK, EC_WORD_TOGETHER, EC_WORD_TOMORROW, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
    [REMATCH_ROUTE34_KEITH - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_TAKE, EC_WORD_CARE, EC_WORD_OUTSIDE, EC_WORD_EXCL, EC_WORD_SEE, EC_WORD_YOU, EC_WORD_LATER, EC_WORD_EXCL, EC_EMPTY_WORD},
    [REMATCH_ROUTE35_BRYAN - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_FLYING, EC_WORD_IS, EC_WORD_GREAT, EC_WORD_EXCL, EC_WORD_LET_S, EC_WORD_BATTLE, EC_WORD_TOMORROW, EC_WORD_EXCL, EC_EMPTY_WORD},
    [REMATCH_ROUTE35_ELLIOT - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_LET_S, EC_WORD_TRAIN, EC_WORD_OUTSIDE, EC_WORD_EXCL, EC_WORD_SEE, EC_WORD_YOU, EC_WORD_TOMORROW, EC_WORD_EXCL, EC_EMPTY_WORD},
    [REMATCH_ROUTE38_DANA - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_LET_S, EC_WORD_TRAIN, EC_WORD_TOMORROW, EC_WORD_MORNING, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
    [REMATCH_ROUTE39_NORMAN - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_THANK_YOU, EC_WORD_MY, EC_WORD_FRIEND, EC_WORD_EXCL, EC_WORD_LET_S, EC_WORD_TRAIN, EC_WORD_TOGETHER, EC_WORD_EXCL, EC_EMPTY_WORD},
    [REMATCH_ROUTE44_VANCE - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_MY, EC_WORD_FLYING, EC_WORD_POKEMON, EC_WORD_IS, EC_WORD_STRONG, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
    [REMATCH_ROUTE47_GRANT - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_LET_S, EC_WORD_WALK, EC_WORD_TOGETHER, EC_WORD_EXCL, EC_WORD_TAKE, EC_WORD_CARE, EC_WORD_OUTSIDE, EC_WORD_EXCL, EC_EMPTY_WORD},
    [REMATCH_LAKE_OF_RAGE_ANDRE - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_LET_S, EC_WORD_ENJOY, EC_WORD_FISHING, EC_WORD_TOGETHER, EC_WORD_TOMORROW, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD, EC_EMPTY_WORD},
    [REMATCH_LAKE_OF_RAGE_LOIS - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_THANK_YOU, EC_WORD_MY, EC_WORD_FRIEND, EC_WORD_EXCL, EC_WORD_TAKE, EC_WORD_CARE, EC_WORD_EXCL, EC_EMPTY_WORD, EC_EMPTY_WORD},
    [REMATCH_LAKE_OF_RAGE_AARON - REMATCH_ROUTE34_SAMUEL] =
        {EC_WORD_LET_S, EC_WORD_TRAIN, EC_WORD_TOGETHER, EC_WORD_TOMORROW, EC_WORD_EXCL, EC_WORD_SEE, EC_WORD_YOU, EC_WORD_LATER, EC_WORD_EXCL},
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
    gSaveBlock1Ptr->callGiftSenders[slot] = rematchIdx >= REMATCH_ROUTE34_SAMUEL
        ? CALL_GIFT_KNOWN_SENDER | (rematchIdx + 1)
        : 0;
    CallFriendship_OnGiftSent(rematchIdx);
    CallGifts_UpdateVisibility();
    return TRUE;
}

u16 CallGifts_Claim(void)
{
    u32 slot, mailSlot, word, nameLength, value = ReadGiftSlot(0);
    u8 encodedSender = gSaveBlock1Ptr->callGiftSenders[0];
    u32 sender = encodedSender & (CALL_GIFT_KNOWN_SENDER - 1);
    const u8 *senderName = sCallGiftMailSender;
    const u16 *mailWords;
    enum Item item;
    struct Mail letter;
    if (value == 0)
        return CALL_GIFT_EMPTY;
    // Keep the whole delivery pending if the letter cannot be preserved.
    for (mailSlot = PARTY_SIZE; mailSlot < MAIL_COUNT; mailSlot++)
        if (gSaveBlock1Ptr->mail[mailSlot].itemId == ITEM_NONE)
            break;
    if (mailSlot == MAIL_COUNT)
        return CALL_GIFT_MAILBOX_FULL;
    item = sCallGiftItems[value - 1];
    if (!AddBagItem(item, 1))
        return CALL_GIFT_BAG_FULL;

    ClearMail(&letter);
    letter.itemId = sCallGiftMailItems[Random() % ARRAY_COUNT(sCallGiftMailItems)];
    mailWords = sCallGiftMailWords[Random() % ARRAY_COUNT(sCallGiftMailWords)];
    if ((encodedSender & CALL_GIFT_KNOWN_SENDER)
     && sender > REMATCH_ROUTE34_SAMUEL
     && sender - REMATCH_ROUTE34_SAMUEL <= ARRAY_COUNT(sJohtoCallGiftMailWords))
    {
        u32 rematchIdx = sender - 1;
        senderName = GetTrainerNameFromId(ACTIVE_REMATCH_TABLE[rematchIdx].trainerIds[0]);
        mailWords = sJohtoCallGiftMailWords[rematchIdx - REMATCH_ROUTE34_SAMUEL];
    }
    for (word = 0; word < MAIL_WORDS_COUNT; word++)
        letter.words[word] = mailWords[word];
    nameLength = min(StringLength(senderName), PLAYER_NAME_LENGTH);
    *StringCopyN(letter.playerName, senderName, nameLength) = EOS;
    // Same native mailbox entry used by SaveMailToPC; the free slot was
    // checked before AddBagItem and no asynchronous operation intervenes.
    gSaveBlock1Ptr->mail[mailSlot] = letter;
    gSpecialVar_0x8009 = letter.itemId;

    // Consume only after both the Bag item and written Mail are delivered.
    for (slot = 0; slot + 1 < CALL_GIFT_CAPACITY; slot++)
    {
        WriteGiftSlot(slot, ReadGiftSlot(slot + 1));
        gSaveBlock1Ptr->callGiftSenders[slot] = gSaveBlock1Ptr->callGiftSenders[slot + 1];
    }
    WriteGiftSlot(CALL_GIFT_CAPACITY - 1, 0);
    gSaveBlock1Ptr->callGiftSenders[CALL_GIFT_CAPACITY - 1] = 0;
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
