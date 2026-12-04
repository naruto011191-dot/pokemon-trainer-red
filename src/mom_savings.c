#include "global.h"
#include "vs_seeker.h"
#include "mom_savings.h"
#include "main.h"
#include "item.h"
#include "random.h"
#include "constants/items.h"
#include "constants/vars.h"
#include "constants/flags.h"
#include "event_data.h"
#include "string_util.h"
#include "strings.h"
#include "script.h"
#include "menu_helpers.h"
#include "money.h"
#include "menu.h"
#include "task.h"
#include "sound.h"
#include "constants/songs.h"
#include "text_window.h"
#include "palette.h"
#include "window.h"
#include "bg.h"
#include "fieldmap.h"
#include "constants/map_types.h"
#include "match_call.h"
#include "mail.h"
#include "constants/easy_chat.h"


#if IS_FRLG
// Adapted from PokemonHnS-Development/pokehns-expansion,
// commit 167aa6d537b109bb229c231ddce4616974c4da71.
// Original gift tables, costs, 25% extra battle credit, and money input UI.
// Persistence uses audited spare flags, preserving Trainer Red's save layout.
#define MAX_PLAYER_MONEY MAX_MONEY

STATIC_ASSERT(FLAG_MOM_SAVINGS_START > DAILY_FLAGS_END, Mom_NotDailyFlags);
STATIC_ASSERT(FLAG_MOM_SAVINGS_END < TRAINER_FLAGS_START, Mom_NotTrainerFlags);
STATIC_ASSERT(ITEMS_COUNT < 4096, Mom_ItemsFitSavedBits);

struct MomSavingsData
{
    u32 momsMoney;
    u16 normalGiftFlags;
    u8 isSavingMoney;
    u8 isInitialized;
};
static struct MomSavingsData sMomSavings;

static u32 MomReadBits(u32 start, u32 width)
{
    u32 bit, value = 0;
    for (bit = 0; bit < width; bit++)
        if (FlagGet(FLAG_MOM_SAVINGS_START + start + bit))
            value |= 1u << bit;
    return value;
}

static void MomWriteBits(u32 start, u32 width, u32 value)
{
    u32 bit;
    for (bit = 0; bit < width; bit++)
    {
        u16 flag = FLAG_MOM_SAVINGS_START + start + bit;
        if (value & (1u << bit))
            FlagSet(flag);
        else
            FlagClear(flag);
    }
}

static struct MomSavingsData *MomLoad(void)
{
    sMomSavings.momsMoney = MomReadBits(0, 20);
    sMomSavings.normalGiftFlags = MomReadBits(20, 10);
    sMomSavings.isSavingMoney = MomReadBits(30, 1);
    sMomSavings.isInitialized = MomReadBits(31, 1);
    return &sMomSavings;
}

static void MomStore(void)
{
    MomWriteBits(0, 20, sMomSavings.momsMoney);
    MomWriteBits(20, 10, sMomSavings.normalGiftFlags);
    MomWriteBits(30, 1, sMomSavings.isSavingMoney);
    MomWriteBits(31, 1, sMomSavings.isInitialized);
}

void InitMomSavings(void)
{
    u32 bit;
    for (bit = 0; bit < 56; bit++)
        FlagClear(FLAG_MOM_SAVINGS_START + bit);
    MomLoad();
    sMomSavings.isInitialized = TRUE;
    MomStore();
}

void Mom_EnsureInitialized(void)
{
    if (!MomLoad()->isInitialized)
        InitMomSavings();
}

void Mom_EnableSaving(bool8 enable)
{
    Mom_EnsureInitialized();
    MomLoad()->isSavingMoney = enable;
    MomStore();
}

bool8 Mom_IsSavingEnabled(void)
{
    Mom_EnsureInitialized();
    return MomLoad()->isSavingMoney;
}

u32 Mom_GetBalance(void)
{
    Mom_EnsureInitialized();
    return MomLoad()->momsMoney;
}
static const struct MomGiftSequential sMomGifts_Sequential[] = {
    {ITEM_SUPER_POTION,      900,    600,   FALSE},
    {ITEM_REPEL,             4000,   270,   FALSE},
    {ITEM_SILK_SCARF,        7000,   600,   FALSE},
    {ITEM_MOON_STONE,        15000,  2100,  FALSE},
    {ITEM_HYPER_POTION,      19000,  1200,  FALSE},
    {ITEM_LEFTOVERS,         30000,  1500,  FALSE},
    {ITEM_CHOICE_BAND,       40000,  100,   FALSE},
    {ITEM_MASTER_BALL,       100000, 50000, FALSE},
};

#define MOM_ITEMS_SEQUENTIAL_COUNT ARRAY_COUNT(sMomGifts_Sequential)

static const u16 sMomGifts_Berries[] = {
    ITEM_PECHA_BERRY,
    ITEM_RAWST_BERRY,
    ITEM_CHERI_BERRY,
    ITEM_ORAN_BERRY,
    ITEM_CHESTO_BERRY,
    ITEM_ASPEAR_BERRY,
    ITEM_PERSIM_BERRY,
};

#define MOM_BERRIES_COUNT ARRAY_COUNT(sMomGifts_Berries)


// Native Easy Chat mail: three rows of three words, signed MOM.
static const u16 sMomLetterWords[][MAIL_WORDS_COUNT] = {
    {EC_WORD_I, EC_WORD_MISS, EC_WORD_YOU,
     EC_WORD_TAKE, EC_WORD_CARE, EC_WORD_EXCL,
     EC_WORD_SEE, EC_WORD_YOU, EC_WORD_SOON},
    {EC_WORD_HERE, EC_WORD_IS, EC_WORD_AN,
     EC_WORD_ITEM, EC_WORD_FOR, EC_WORD_YOU,
     EC_WORD_ENJOY, EC_WORD_IT, EC_WORD_EXCL},
    {EC_WORD_I_AM, EC_WORD_ALWAYS, EC_WORD_HERE,
     EC_WORD_FOR, EC_WORD_YOU, EC_WORD_EXCL,
     EC_WORD_PLEASE, EC_WORD_TAKE, EC_WORD_CARE},
};
static const u8 sMomLetterSender[] = _("MOM");

static void Mom_SendPurchaseLetter(void)
{
    struct Mail letter;
    u32 i, message;
    // A full mailbox must never block an item purchase or overwrite letters.
    for (i = PARTY_SIZE; i < MAIL_COUNT; i++)
        if (gSaveBlock1Ptr->mail[i].itemId == ITEM_NONE)
            break;
    if (i == MAIL_COUNT)
        return;
    ClearMail(&letter);
    message = Random() % ARRAY_COUNT(sMomLetterWords);
    for (i = 0; i < MAIL_WORDS_COUNT; i++)
        letter.words[i] = sMomLetterWords[message][i];
    StringCopy(letter.playerName, sMomLetterSender);
    letter.itemId = ITEM_ORANGE_MAIL;
    SaveMailToPC(&letter);
}

bool8 Mom_CheckForGiftPurchase(u32 newBalance, u32 oldBalance, bool8 isAutomatic)
{
    struct MomSavingsData *mom;
    u32 i;
    u16 item = ITEM_NONE, quantity = 1, cost = 0;
    if (MomReadBits(47, 1))
        return FALSE;
    mom = MomLoad();
    for (i = 0; i < MOM_ITEMS_SEQUENTIAL_COUNT; i++)
    {
        if (!(mom->normalGiftFlags & (1u << i))
         && newBalance >= sMomGifts_Sequential[i].threshold)
        {
            item = sMomGifts_Sequential[i].itemId;
            cost = sMomGifts_Sequential[i].cost;
            break;
        }
    }
    if (item == ITEM_NONE)
    {
        if (!isAutomatic || newBalance / MOM_RANDOM_THRESHOLD <= oldBalance / MOM_RANDOM_THRESHOLD)
            return FALSE;
        item = sMomGifts_Berries[Random() % MOM_BERRIES_COUNT];
        quantity = MOM_BERRY_QUANTITY;
        cost = MOM_BERRY_COST;
    }
    if (mom->momsMoney < cost)
        return FALSE;
    // Commit the debit and one-time flag only if storage accepts the gift.
    if (!AddPCItem((enum Item)item, quantity))
        return FALSE;
    Mom_SendPurchaseLetter();
    mom->momsMoney -= cost;
    if (i < MOM_ITEMS_SEQUENTIAL_COUNT)
        mom->normalGiftFlags |= 1u << i;
    MomStore();
    MomWriteBits(32, 12, item);
    MomWriteBits(44, 3, quantity);
    MomWriteBits(47, 1, TRUE);
    return TRUE;
}

bool8 Mom_TryDepositMoney(u32 amount)
{
    u32 oldBalance = Mom_GetBalance();
    if (amount > MOM_MAX_MONEY - oldBalance)
        return FALSE;
    sMomSavings.momsMoney = oldBalance + amount;
    MomStore();
    Mom_CheckForGiftPurchase(sMomSavings.momsMoney, oldBalance, FALSE);
    return TRUE;
}

bool8 Mom_AutoDepositFromBattle(u32 amount)
{
    u32 oldBalance = Mom_GetBalance();
    amount = min(amount, MOM_MAX_MONEY - oldBalance);
    if (amount == 0)
        return FALSE;
    sMomSavings.momsMoney = oldBalance + amount;
    MomStore();
    Mom_CheckForGiftPurchase(sMomSavings.momsMoney, oldBalance, TRUE);
    return TRUE;
}

bool8 Mom_TryWithdrawMoney(u32 amount)
{
    u32 balance = Mom_GetBalance();
    if (amount > balance)
        return FALSE;
    sMomSavings.momsMoney = balance - amount;
    MomStore();
    return TRUE;
}

extern const u8 EventScript_MomGiftCall[];
bool8 Mom_TryTriggerGiftCall(void)
{
    u8 mapType = gMapHeader.mapType;
    if (!MomReadBits(31, 1) || !MomReadBits(47, 1) || IsMatchCallTaskActive()
     || !IsVsSeekerEnabled())
        return FALSE;
    if (mapType != MAP_TYPE_ROUTE && mapType != MAP_TYPE_OCEAN_ROUTE
     && mapType != MAP_TYPE_CITY && mapType != MAP_TYPE_TOWN)
        return FALSE;
    ScriptContext_SetupScript(EventScript_MomGiftCall);
    return TRUE;
}

u16 Mom_PrepareGiftNotice(void)
{
    u16 item, quantity;
    if (!MomReadBits(47, 1))
        return FALSE;
    item = MomReadBits(32, 12);
    quantity = MomReadBits(44, 3);
    CopyItemNameHandlePlural((enum Item)item, gStringVar1, quantity);
    return TRUE;
}

void Mom_ClearGiftNotice(void)
{
    MomWriteBits(47, 1, FALSE);
}

u16 Mom_CanDeposit(void)
{
    return GetMoney(&gSaveBlock1Ptr->money) != 0 && Mom_GetBalance() < MOM_MAX_MONEY;
}

u16 Mom_CanWithdraw(void)
{
    return Mom_GetBalance() != 0 && GetMoney(&gSaveBlock1Ptr->money) < MAX_MONEY;
}

static const u8 sText_MomHowMuchDeposit[] = _("How much would you like to\ndeposit with your MOM?");
static const u8 sText_MomHowMuchWithdraw[] = _("How much would you like to\nwithdraw from your MOM?");

static bool8 MomAdjustQuantity(u32 *quantity, u32 max)
{
    u32 valBefore = *quantity;

    if (JOY_REPEAT(DPAD_ANY) == DPAD_UP)
    {
        (*quantity)++;
        if (*quantity > max)
            *quantity = 1;

        if (*quantity == valBefore)
            return FALSE;

        PlaySE(SE_SELECT);
        return TRUE;
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_DOWN)
    {
        if (*quantity <= 1)
            *quantity = max + 1;
        (*quantity)--;

        if (*quantity == valBefore)
            return FALSE;

        PlaySE(SE_SELECT);
        return TRUE;
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_RIGHT)
    {
        *quantity += 100;
        if (*quantity > max)
            *quantity = max;

        if (*quantity == valBefore)
            return FALSE;

        PlaySE(SE_SELECT);
        return TRUE;
    }
    else if (JOY_REPEAT(DPAD_ANY) == DPAD_LEFT)
    {
        if (*quantity <= 100)
            *quantity = 1;
        else
            *quantity -= 100;

        if (*quantity == valBefore)
            return FALSE;

        PlaySE(SE_SELECT);
        return TRUE;
    }

    return FALSE;
}
// ===== Money Input UI =====

#define MOM_MAX_INPUT 999999

enum {
    WIN_MOM_MONEY,
    WIN_MOM_INPUT,
    WIN_MOM_MESSAGE,
};

static const struct WindowTemplate sMomInputWindowTemplates[] = {
    [WIN_MOM_MONEY] = {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 10,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x001E,
    },
    [WIN_MOM_INPUT] = {
        .bg = 0,
        .tilemapLeft = 19,
        .tilemapTop = 11,
        .width = 9,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x018E,
    },
    [WIN_MOM_MESSAGE] = {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 27,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 0x01A2,
    },
    DUMMY_WIN_TEMPLATE
};

static u32 sMomInputAmount = 0;
static u32 sMomInputMaxAmount = 0;

#define tIsDeposit      data[0]
#define tWindowMoney    data[1]
#define tWindowInput    data[2]
#define tWindowMessage  data[3]

static void Task_MomInput_ShowMessage(u8 taskId);
static void Task_MomInput_InitAmountDialogue(u8 taskId);
static void Task_MomInput_HandleInput(u8 taskId);
static void MomInput_CleanupWindows(u8 taskId);

static void MomInput_DisplayMessage(u8 taskId, const u8 *text, TaskFunc callback)
{
    s16 *data = gTasks[taskId].data;
    DisplayMessageAndContinueTask(taskId, tWindowMessage, 10, 14, FONT_NORMAL, GetPlayerTextSpeedDelay(), text, callback);
    ScheduleBgCopyTilemapToVram(0);
}

static void MomInput_PrintAmount(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    FillWindowPixelBuffer(tWindowInput, PIXEL_FILL(1));
    PrintMoneyAmount(tWindowInput, 0, 1, sMomInputAmount, 0);
}

static void Task_MomInput_ShowMessage(u8 taskId)
{
    s16 *data = gTasks[taskId].data;
    const u8 *text = tIsDeposit ? sText_MomHowMuchDeposit : sText_MomHowMuchWithdraw;
    MomInput_DisplayMessage(taskId, text, Task_MomInput_InitAmountDialogue);
}

static void Task_MomInput_InitAmountDialogue(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    DrawStdFrameWithCustomTileAndPalette(tWindowInput, FALSE, 1, 13);
    MomInput_PrintAmount(taskId);
    ScheduleBgCopyTilemapToVram(0);

    gTasks[taskId].func = Task_MomInput_HandleInput;
}

static void Task_MomInput_HandleInput(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    if (MomAdjustQuantity(&sMomInputAmount, sMomInputMaxAmount) == TRUE)
    {
        MomInput_PrintAmount(taskId);
    }
    else if (JOY_NEW(A_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_0x8000 = TRUE;

        if (tIsDeposit)
        {
            if (sMomInputAmount <= GetMoney(&gSaveBlock1Ptr->money)
             && Mom_TryDepositMoney(sMomInputAmount))
                RemoveMoney(&gSaveBlock1Ptr->money, sMomInputAmount);
        }
        else
        {
            if (sMomInputAmount <= MAX_MONEY - GetMoney(&gSaveBlock1Ptr->money)
             && Mom_TryWithdrawMoney(sMomInputAmount))
                AddMoney(&gSaveBlock1Ptr->money, sMomInputAmount);
        }

        MomInput_CleanupWindows(taskId);
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
    else if (JOY_NEW(B_BUTTON))
    {
        PlaySE(SE_SELECT);
        gSpecialVar_0x8000 = 0;

        MomInput_CleanupWindows(taskId);
        DestroyTask(taskId);
        ScriptContext_Enable();
    }
}

static void MomInput_CleanupWindows(u8 taskId)
{
    s16 *data = gTasks[taskId].data;

    RemoveMoneyLabelObject();

    ClearStdWindowAndFrameToTransparent(tWindowMoney, FALSE);
    ClearWindowTilemap(tWindowMoney);
    RemoveWindow(tWindowMoney);

    ClearStdWindowAndFrameToTransparent(tWindowInput, FALSE);
    ClearWindowTilemap(tWindowInput);
    RemoveWindow(tWindowInput);

    ClearDialogWindowAndFrameToTransparent(tWindowMessage, FALSE);
    ClearWindowTilemap(tWindowMessage);
    RemoveWindow(tWindowMessage);

    ScheduleBgCopyTilemapToVram(0);
}

static void Task_MomInputUnavailable(u8 taskId)
{
    DestroyTask(taskId);
    ScriptContext_Enable();
}

static void MomInput_Open(bool8 isDeposit)
{
    if ((isDeposit && !Mom_CanDeposit()) || (!isDeposit && !Mom_CanWithdraw()))
    {
        CreateTask(Task_MomInputUnavailable, 8);
        return;
    }

    u8 taskId = CreateTask(Task_MomInput_ShowMessage, 8);
    s16 *data = gTasks[taskId].data;

    tWindowMoney = AddWindow(&sMomInputWindowTemplates[WIN_MOM_MONEY]);
    tWindowInput = AddWindow(&sMomInputWindowTemplates[WIN_MOM_INPUT]);
    tWindowMessage = AddWindow(&sMomInputWindowTemplates[WIN_MOM_MESSAGE]);

    DeactivateAllTextPrinters();
    LoadUserWindowBorderGfx(tWindowMoney, 1, BG_PLTT_ID(13));
    LoadMessageBoxGfx(tWindowMoney, 0xA, BG_PLTT_ID(14));
    PutWindowTilemap(tWindowMoney);
    PutWindowTilemap(tWindowMessage);

    tIsDeposit = isDeposit;
    sMomInputAmount = 1;

    if (isDeposit)
        PrintMoneyAmountInMoneyBoxWithBorder(tWindowMoney, 1, 13, GetMoney(&gSaveBlock1Ptr->money));
    else
        PrintMoneyAmountInMoneyBoxWithBorder(tWindowMoney, 1, 13, Mom_GetBalance());

    AddMoneyLabelObject(19, 11);

    if (isDeposit)
    {
        u32 momsRemainingCapacity = MOM_MAX_MONEY - Mom_GetBalance();
        u32 playersAvailableMoney = GetMoney(&gSaveBlock1Ptr->money);
        sMomInputMaxAmount = min(MOM_MAX_INPUT, min(playersAvailableMoney, momsRemainingCapacity));
    }
    else
    {
        u32 playersWalletCapacity = MAX_PLAYER_MONEY - GetMoney(&gSaveBlock1Ptr->money);
        u32 momsAvailableMoney = Mom_GetBalance();
        sMomInputMaxAmount = min(MOM_MAX_INPUT, min(momsAvailableMoney, playersWalletCapacity));
    }

    ScriptContext_Stop();
}



void Special_MomEnableSaving(void)
{
    Mom_EnableSaving(TRUE);
}

void Special_MomDisableSaving(void)
{
    Mom_EnableSaving(FALSE);
}

void Special_MomGetBalance(void)
{
    u32 balance = Mom_GetBalance();
    ConvertIntToDecimalStringN(gStringVar1, balance, STR_CONV_MODE_LEFT_ALIGN, 6);
    StringExpandPlaceholders(gStringVar2, gText_PokedollarVar1);
    gSpecialVar_Result = balance;
}

void Special_MomDeposit(void)
{
    u32 amount = gSpecialVar_0x8000;
    bool8 success = Mom_TryDepositMoney(amount);
    gSpecialVar_Result = success;
}

void Special_MomWithdraw(void)
{
    u32 amount = gSpecialVar_0x8000;
    bool8 success = Mom_TryWithdrawMoney(amount);
    gSpecialVar_Result = success;
}

void Special_MomIsSavingEnabled(void)
{
    gSpecialVar_Result = Mom_IsSavingEnabled();
}

void Special_MomEnsureInitialized(void)
{
    Mom_EnsureInitialized();
    Mom_CheckForGiftPurchase(Mom_GetBalance(), Mom_GetBalance(), FALSE);
}

void Special_MomOpenDepositInput(void)
{
    MomInput_Open(TRUE);
}

void Special_MomOpenWithdrawInput(void)
{
    MomInput_Open(FALSE);
}

#undef tIsDeposit
#undef tWindowMoney
#undef tWindowInput
#undef tWindowMessage

#else
void InitMomSavings(void) {}
void Mom_EnsureInitialized(void) {}
void Mom_ClearGiftNotice(void) {}
void Special_MomEnableSaving(void) {}
void Special_MomDisableSaving(void) {}
void Special_MomGetBalance(void) {}
void Special_MomDeposit(void) {}
void Special_MomWithdraw(void) {}
void Special_MomIsSavingEnabled(void) {}
void Special_MomEnsureInitialized(void) {}
void Special_MomOpenDepositInput(void) {}
void Special_MomOpenWithdrawInput(void) {}
void Mom_EnableSaving(bool8 enable) {}
bool8 Mom_TryDepositMoney(u32 amount) { return FALSE; }
bool8 Mom_AutoDepositFromBattle(u32 amount) { return FALSE; }
bool8 Mom_TryWithdrawMoney(u32 amount) { return FALSE; }
bool8 Mom_CheckForGiftPurchase(u32 n, u32 o, bool8 a) { return FALSE; }
bool8 Mom_IsSavingEnabled(void) { return FALSE; }
u32 Mom_GetBalance(void) { return 0; }
bool8 Mom_TryTriggerGiftCall(void) { return FALSE; }
u16 Mom_PrepareGiftNotice(void) { return FALSE; }
u16 Mom_CanDeposit(void) { return FALSE; }
u16 Mom_CanWithdraw(void) { return FALSE; }
#endif
