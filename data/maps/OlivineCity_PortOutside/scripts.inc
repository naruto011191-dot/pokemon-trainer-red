@ Johto V4: OlivineCity_PortOutside, geografia; nessuna storia o NPC
OlivineCity_PortOutside_MapScripts::
    .byte 0

TrainerRed_OlivinePort_EventScript_SailorKanto::
    lock
    faceplayer
    msgbox TrainerRed_OlivinePort_Text_TravelToKanto, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, TrainerRed_OlivinePort_EventScript_SailorKanto_Cancel
    setvar VAR_0x8004, SEAGALLOP_OLIVINE_CITY
    setvar VAR_0x8006, SEAGALLOP_VERMILION_CITY
    goto EventScript_SailToDest
    end

TrainerRed_OlivinePort_EventScript_SailorKanto_Cancel::
    release
    end

TrainerRed_OlivinePort_Text_TravelToKanto::
    .string "Would you like to sail to KANTO\n"
    .string "aboard the SEAGALLOP?$"

OlivineCity_PortOutside_EventScript_FarawaySailor::
    lock
    faceplayer
    checkitem ITEM_OLD_SEA_MAP
    goto_if_eq VAR_RESULT, FALSE, OlivineCity_PortOutside_EventScript_FarawaySailorNoMap
    msgbox OlivineCity_PortOutside_Text_TravelToFaraway, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, TrainerRed_OlivinePort_EventScript_SailorKanto_Cancel
    warp MAP_FARAWAY_ISLAND, 12, 13
    waitstate
    release
    end

OlivineCity_PortOutside_EventScript_FarawaySailorNoMap:
    msgbox OlivineCity_PortOutside_Text_FarawaySailorNoMap
    release
    end

OlivineCity_PortOutside_Text_FarawaySailorNoMap:
    .string "I've heard of FARAWAY ISLAND, but\n"
    .string "I'd need a chart to get us there.$"

OlivineCity_PortOutside_Text_TravelToFaraway:
    .string "That OLD SEA MAP shows the way!\p"
    .string "Shall we sail to FARAWAY ISLAND?$"
