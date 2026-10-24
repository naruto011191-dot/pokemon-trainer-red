FrontCity_Mart_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CallGiftDeliveryman_OnLoad
        .byte 0

FrontCity_Mart_EventScript_Clerk::
        lock
        faceplayer
        message gText_HowMayIServeYou
        waitmessage
        pokemart FrontCity_Mart_Items
        msgbox gText_PleaseComeAgain
        release
        end

FrontCity_Mart_EventScript_CooltrainerF::
        msgbox FrontCity_Mart_Text_CooltrainerF, MSGBOX_NPC
        end

FrontCity_Mart_EventScript_BaldingMan::
        msgbox FrontCity_Mart_Text_BaldingMan, MSGBOX_NPC
        end

        .align 2
FrontCity_Mart_Items::
        .2byte ITEM_ULTRA_BALL
        .2byte ITEM_MAX_POTION
        .2byte ITEM_FULL_RESTORE
        .2byte ITEM_FULL_HEAL
        .2byte ITEM_MAX_REPEL
        .2byte ITEM_NONE
        release
        end
