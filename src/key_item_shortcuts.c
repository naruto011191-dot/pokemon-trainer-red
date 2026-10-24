#include "global.h"
#include "key_item_shortcuts.h"
#include "item_menu.h"
#include "event_data.h"
#include "event_scripts.h"
#include "event_object_movement.h"
#include "event_object_lock.h"
#include "field_player_avatar.h"
#include "overworld.h"
#include "script.h"
#include "script_menu.h"
#include "menu.h"
#include "string_util.h"
#include "task.h"
#include "window.h"
#include "bg.h"
#include "constants/flags.h"

#if IS_FRLG
#define SHORTCUT_EXTRA_BITS 12
#define SHORTCUT_INITIALIZED_FLAG FLAG_0x4FF

STATIC_ASSERT(ITEMS_COUNT <= (1 << SHORTCUT_EXTRA_BITS), Shortcut_ItemIdsFit);
STATIC_ASSERT(FLAG_0x227 > FLAG_HIDE_CALL_GIFT_DELIVERYMAN, Shortcut_AfterPostman);
STATIC_ASSERT(FLAG_0x3D0 > DAILY_FLAGS_END, Shortcut_AfterDailyFlags);
STATIC_ASSERT(FLAG_0x4F8 > FLAG_MOM_SAVINGS_END, Shortcut_AfterMom);
STATIC_ASSERT(SHORTCUT_INITIALIZED_FLAG < TRAINER_FLAGS_START, Shortcut_BeforeTrainers);

static const u16 sShortcutSavedFlags[] = {
    FLAG_0x227, FLAG_0x228, FLAG_0x229, FLAG_0x22A, FLAG_0x22B,
    FLAG_0x22C, FLAG_0x22D, FLAG_0x22E, FLAG_0x22F,
    FLAG_0x3D0, FLAG_0x3D1, FLAG_0x3D2, FLAG_0x3D3,
    FLAG_0x3D4, FLAG_0x3D5, FLAG_0x3D6, FLAG_0x3D7,
    FLAG_UNUSED_0x4A7, FLAG_UNUSED_0x4A8, FLAG_UNUSED_0x4A9,
    FLAG_UNUSED_0x4AA, FLAG_UNUSED_0x4AB, FLAG_UNUSED_0x4AC,
    FLAG_UNUSED_0x4AD, FLAG_UNUSED_0x4AE, FLAG_UNUSED_0x4AF,
    FLAG_0x4BD, FLAG_0x4BE, FLAG_0x4BF,
    FLAG_0x4F8, FLAG_0x4F9, FLAG_0x4FA, FLAG_0x4FB,
    FLAG_0x4FC, FLAG_0x4FD, FLAG_0x4FE,
};
STATIC_ASSERT(ARRAY_COUNT(sShortcutSavedFlags) == 3 * SHORTCUT_EXTRA_BITS, Shortcut_SavedBits);

static void EnsureShortcutStorage(void)
{
    u32 i;
    if (FlagGet(SHORTCUT_INITIALIZED_FLAG))
        return;
    for (i = 0; i < ARRAY_COUNT(sShortcutSavedFlags); i++)
        FlagClear(sShortcutSavedFlags[i]);
    FlagSet(SHORTCUT_INITIALIZED_FLAG);
}

static enum Item ReadShortcut(u32 slot)
{
    u32 bit, item = 0;
    if (slot == 0)
        return gSaveBlock1Ptr->registeredItem;
    for (bit = 0; bit < SHORTCUT_EXTRA_BITS; bit++)
        if (FlagGet(sShortcutSavedFlags[(slot - 1) * SHORTCUT_EXTRA_BITS + bit]))
            item |= 1u << bit;
    return item;
}

static void WriteShortcut(u32 slot, enum Item item)
{
    u32 bit;
    if (slot == 0)
    {
        gSaveBlock1Ptr->registeredItem = item;
        return;
    }
    for (bit = 0; bit < SHORTCUT_EXTRA_BITS; bit++)
    {
        u16 flag = sShortcutSavedFlags[(slot - 1) * SHORTCUT_EXTRA_BITS + bit];
        if ((u32)item & (1u << bit))
            FlagSet(flag);
        else
            FlagClear(flag);
    }
}

static bool8 IsUsableShortcut(enum Item item)
{
    return item > ITEM_NONE && item < ITEMS_COUNT
        && GetItemPocket(item) == POCKET_KEY_ITEMS
        && GetItemFieldFunc(item) != NULL
        && CheckBagHasItem(item, 1);
}

// Compact stale entries and duplicates; never lose a valid registered item.
static u32 CollectShortcuts(enum Item *items)
{
    u32 slot, count = 0, i;
    EnsureShortcutStorage();
    for (slot = 0; slot < KEY_ITEM_SHORTCUT_CAPACITY; slot++)
    {
        enum Item item = ReadShortcut(slot);
        if (!IsUsableShortcut(item))
            continue;
        for (i = 0; i < count && items[i] != item; i++);
        if (i == count)
            items[count++] = item;
    }
    for (slot = 0; slot < KEY_ITEM_SHORTCUT_CAPACITY; slot++)
        WriteShortcut(slot, slot < count ? items[slot] : ITEM_NONE);
    return count;
}

bool8 KeyItemShortcuts_IsRegistered(enum Item item)
{
    u32 slot;
    if (item == ITEM_NONE)
        return FALSE;
    EnsureShortcutStorage();
    for (slot = 0; slot < KEY_ITEM_SHORTCUT_CAPACITY; slot++)
        if (ReadShortcut(slot) == item)
            return TRUE;
    return FALSE;
}

bool8 KeyItemShortcuts_Toggle(enum Item item)
{
    enum Item items[KEY_ITEM_SHORTCUT_CAPACITY];
    u32 count = CollectShortcuts(items), i, slot;
    for (i = 0; i < count; i++)
        if (items[i] == item)
        {
            for (slot = i; slot + 1 < count; slot++)
                WriteShortcut(slot, items[slot + 1]);
            WriteShortcut(count - 1, ITEM_NONE);
            return TRUE;
        }
    if (count == KEY_ITEM_SHORTCUT_CAPACITY || !IsUsableShortcut(item))
        return FALSE;
    WriteShortcut(count, item);
    return TRUE;
}

void KeyItemShortcuts_SwapBikes(void)
{
    u32 slot;
    EnsureShortcutStorage();
    for (slot = 0; slot < KEY_ITEM_SHORTCUT_CAPACITY; slot++)
    {
        enum Item item = ReadShortcut(slot);
        if (item == ITEM_MACH_BIKE)
            WriteShortcut(slot, ITEM_ACRO_BIKE);
        else if (item == ITEM_ACRO_BIKE)
            WriteShortcut(slot, ITEM_MACH_BIKE);
    }
}

static EWRAM_DATA enum Item sFieldShortcutItems[KEY_ITEM_SHORTCUT_CAPACITY] = {0};

static void Task_HandleShortcutMenu(u8 taskId)
{
    s8 selection;
    enum Item item;
    u8 itemTask;
    // Ignore the SELECT press that opened the menu and allow its graphics to copy.
    if (gTasks[taskId].data[1] != 0)
    {
        gTasks[taskId].data[1]--;
        return;
    }
    if (IsDma3ManagerBusyWithBgCopy())
        return;
    selection = Menu_ProcessInput();
    if (selection == MENU_NOTHING_CHOSEN)
        return;
    ClearToTransparentAndRemoveWindow(gTasks[taskId].data[0]);
    ScheduleBgCopyTilemapToVram(0);
    DestroyTask(taskId);
    if (selection == MENU_B_PRESSED)
    {
        ScriptUnfreezeObjectEvents();
        UnlockPlayerFieldControls();
        return;
    }
    item = sFieldShortcutItems[selection];
    gSpecialVar_ItemId = item;
    itemTask = CreateTask(GetItemFieldFunc(item), 8);
    gTasks[itemTask].data[3] = TRUE; // tUsingRegisteredKeyItem in item_use.c
}

static void Task_InitShortcutMenu(u8 taskId)
{
    struct MenuAction actions[KEY_ITEM_SHORTCUT_CAPACITY];
    u32 count = gTasks[taskId].data[2], i, width = 0;
    u8 windowId;
    // Map-name popup cleanup schedules VRAM writes. Do not reuse its window
    // or shared frame palette until those writes have completed.
    if (gTasks[taskId].data[1] != 0)
    {
        gTasks[taskId].data[1]--;
        return;
    }
    if (IsDma3ManagerBusyWithBgCopy())
        return;
    for (i = 0; i < count; i++)
    {
        u32 textWidth;
        actions[i].text = GetItemName(sFieldShortcutItems[i]);
        actions[i].func.void_u8 = NULL;
        textWidth = GetStringWidth(FONT_NORMAL, actions[i].text, 0);
        if (textWidth > width)
            width = textWidth;
    }
    width = (width + 7) / 8 + 2;
    if (width > 26)
        width = 26;
    // The map-name popup overwrites palette 14. Reload the normal menu frame
    // and text palettes just as the Start menu does after a map transition.
    LoadMessageBoxAndBorderGfx();
    windowId = CreateWindowFromRect(0, 0, width, count * 2);
    SetStandardWindowBorderStyle(windowId, FALSE);
    PrintMenuTable(windowId, count, actions);
    InitMenuInUpperLeftCornerNormal(windowId, count, 0);
    ScheduleBgCopyTilemapToVram(0);
    gTasks[taskId].data[0] = windowId;
    gTasks[taskId].data[1] = 1;
    gTasks[taskId].func = Task_HandleShortcutMenu;
}

bool8 KeyItemShortcuts_Open(void)
{
    u32 count;
    u8 taskId;
    if (FuncIsActiveTask(Task_InitShortcutMenu) || FuncIsActiveTask(Task_HandleShortcutMenu))
        return TRUE;
    count = CollectShortcuts(sFieldShortcutItems);
    if (count == 0)
    {
        ScriptContext_SetupScript(EventScript_SelectWithoutRegisteredItem);
        return TRUE;
    }
    LockPlayerFieldControls();
    FreezeObjectEvents();
    PlayerFreeze();
    StopPlayerAvatar();
    taskId = CreateTask(Task_InitShortcutMenu, 8);
    gTasks[taskId].data[1] = 2;
    gTasks[taskId].data[2] = count;
    return TRUE;
}

#else
bool8 KeyItemShortcuts_IsRegistered(enum Item item)
{
    return item != ITEM_NONE && gSaveBlock1Ptr->registeredItem == item;
}
bool8 KeyItemShortcuts_Toggle(enum Item item)
{
    gSaveBlock1Ptr->registeredItem = gSaveBlock1Ptr->registeredItem == item ? ITEM_NONE : item;
    return TRUE;
}
bool8 KeyItemShortcuts_Open(void) { return FALSE; }
void KeyItemShortcuts_SwapBikes(void) {}
#endif
