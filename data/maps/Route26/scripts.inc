@ Johto V4: Route26, geografia; nessuna storia o NPC
Route26_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route26_EventScript_Gaven::
    trainerbattle_single TRAINER_ROUTE26_GAVEN, Route26_Text_GAVENSeen, Route26_Text_ExtraTrainersDefeat
    msgbox Route26_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route26_Text_GAVENSeen:
    .string "If you are heading to the LEAGUE,\nshow me that you are ready.$"

Route26_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route26_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
