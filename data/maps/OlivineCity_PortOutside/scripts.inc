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

OlivineCity_PortOutside_EventScript_HoennSailor::
    msgbox OlivineCity_PortOutside_Text_HoennSailor, MSGBOX_NPC
    end

OlivineCity_PortOutside_Text_HoennSailor:
    .string "This ship will set sail for Hoenn.\p"
    .string "Sorry, it's still too early to board.$"
