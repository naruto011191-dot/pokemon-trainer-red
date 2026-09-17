FourIsland_House2_Frlg_MapScripts::
	.byte 0
FourIsland_House2_EventScript_OvalCharm::
        lock
        checkitemspace ITEM_OVAL_CHARM
        goto_if_eq VAR_RESULT, FALSE, FourIsland_House2_EventScript_OvalCharmNoRoom
        giveitem ITEM_OVAL_CHARM
        setflag FLAG_HIDE_FOUR_ISLAND_OVAL_CHARM
        removeobject LOCALID_OVAL_CHARM
        release
        end

FourIsland_House2_EventScript_OvalCharmNoRoom::
        msgbox FourIsland_House2_Text_OvalCharmNoRoom, MSGBOX_DEFAULT
        release
        end


FourIsland_House2_Text_OvalCharmNoRoom::
        .string "There's no room for this item.$"
