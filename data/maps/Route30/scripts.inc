@ Johto V4: Route30, geografia; nessuna storia o NPC
Route30_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route30_EventScript_Bugcatcher_Don::
    trainerbattle_single TRAINER_ROUTE30_DON, Route30_Text_DONSeen, Route30_Text_ExtraTrainersDefeat
    msgbox Route30_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route30_Text_DONSeen:
    .string "My bug POKéMON grow stronger\nevery day. Come see for yourself!$"

Route30_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route30_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
