#ifndef GUARD_KEY_ITEM_SHORTCUTS_H
#define GUARD_KEY_ITEM_SHORTCUTS_H

#include "item.h"

#define KEY_ITEM_SHORTCUT_CAPACITY 4

// FRLG persistence reserves 36 audited spare saved flags for slots 2-4:
// 0x227..0x22F, 0x3D0..0x3D7, 0x4A7..0x4AF, 0x4BD..0x4BF,
// 0x4F8..0x4FE. 0x4FF is the initialization marker.
// Slot 1 keeps SaveBlock1.registeredItem. SaveBlock layout is unchanged.
bool8 KeyItemShortcuts_IsRegistered(enum Item item);
bool8 KeyItemShortcuts_Toggle(enum Item item);
bool8 KeyItemShortcuts_Open(void);
void KeyItemShortcuts_SwapBikes(void);

#endif
