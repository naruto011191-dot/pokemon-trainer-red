MahoganyTown_Shop_MapScripts::
    .byte 0

MahoganyTown_Shop_EventScript_Granny::
    lock
    faceplayer
    message gText_HowMayIServeYou
    waitmessage
    pokemart MahoganyTown_Shop_GrannyItems
    msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
    release
    end

    .align 2
MahoganyTown_Shop_GrannyItems:
    .2byte ITEM_RAGE_CANDY_BAR
    .2byte ITEM_ENERGY_POWDER
    .2byte ITEM_ENERGY_ROOT
    .2byte ITEM_HEAL_POWDER
    .2byte ITEM_REVIVAL_HERB
    .2byte ITEM_NONE
