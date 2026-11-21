@ Johto V4: Route43, geografia; nessuna storia o NPC
Route43_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route43_EventScript_Spencer::
    trainerbattle_single TRAINER_ROUTE43_SPENCER, Route43_Text_SPENCERSeen, Route43_Text_SPENCERBeaten
    msgbox Route43_Text_SPENCERAfter, MSGBOX_AUTOCLOSE
    end

Route43_Text_SPENCERSeen:
    .string "I'm hiking to the LAKE OF RAGE.\nA battle sounds like a good stop!$"

Route43_Text_SPENCERBeaten:
    .string "You made that look easy!$"

Route43_Text_SPENCERAfter:
    .string "I'd better get back on the trail.$"

Route43_EventScript_Marvin::
    trainerbattle_single TRAINER_ROUTE43_MARVIN, Route43_Text_MARVINSeen, Route43_Text_ExtraTrainersDefeat
    msgbox Route43_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route43_Text_MARVINSeen:
    .string "My line has been quiet all day.\nA battle would liven things up!$"

Route43_EventScript_Ron::
    trainerbattle_single TRAINER_ROUTE43_RON, Route43_Text_RONSeen, Route43_Text_ExtraTrainersDefeat
    msgbox Route43_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route43_Text_RONSeen:
    .string "I brought my favorites along.\nWould you like to meet them?$"

Route43_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route43_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
