@ Johto V4: LakeOfRage_House1, geografia; nessuna storia o NPC
LakeOfRage_House1_MapScripts::
    .byte 0

LakeOfRage_House1_EventScript_Fisher::
    lock
    faceplayer
    goto_if_set FLAG_LAKE_OF_RAGE_CLEAR_AMULET_RECEIVED, LakeOfRage_House1_EventScript_FishingTalk
    msgbox LakeOfRage_House1_Text_FoundAmulet, MSGBOX_DEFAULT
    giveitem ITEM_CLEAR_AMULET
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_LAKE_OF_RAGE_CLEAR_AMULET_RECEIVED

LakeOfRage_House1_EventScript_FishingTalk:
    msgbox LakeOfRage_House1_Text_FishingTalk, MSGBOX_DEFAULT
    release
    end

LakeOfRage_House1_Text_FoundAmulet:
    .string "I found this while I was fishing.\n"
    .string "Here, you can have it!$"

LakeOfRage_House1_Text_FishingTalk:
    .string "It's been getting busier around\n"
    .string "these parts lately.\p"
    .string "I haven't been catching many good\n"
    .string "fish lately, either.$"
