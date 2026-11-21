@ Johto V4: Route42, geografia; nessuna storia o NPC
Route42_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route42_EventScript_Shane::
    trainerbattle_single TRAINER_ROUTE42_SHANE, Route42_Text_SHANESeen, Route42_Text_SHANEBeaten
    msgbox Route42_Text_SHANEAfter, MSGBOX_AUTOCLOSE
    end

Route42_Text_SHANESeen:
    .string "I came here to study cave POKéMON.\nFirst, let's see yours in action!$"

Route42_Text_SHANEBeaten:
    .string "I have some notes to take!$"

Route42_Text_SHANEAfter:
    .string "I wonder what lives deeper inside.$"
