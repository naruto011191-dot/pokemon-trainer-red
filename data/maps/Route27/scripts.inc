@ Johto V4: Route27, geografia; nessuna storia o NPC
Route27_MapScripts::
    .byte 0

Route27_EventScript_Reena::
    trainerbattle_single TRAINER_ROUTE27_REENA, Route27_Text_REENASeen, Route27_Text_ExtraTrainersDefeat
    msgbox Route27_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route27_Text_REENASeen:
    .string "I saved my best strategy for the\nlast stretch of this trail.$"

Route27_EventScript_Megan::
    trainerbattle_single TRAINER_ROUTE27_MEGAN, Route27_Text_MEGANSeen, Route27_Text_ExtraTrainersDefeat
    msgbox Route27_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route27_Text_MEGANSeen:
    .string "We have come a long way. Shall\nwe put our training to the test?$"

Route27_EventScript_Brian::
    trainerbattle_single TRAINER_ROUTE27_BRIAN, Route27_Text_BRIANSeen, Route27_Text_ExtraTrainersDefeat
    msgbox Route27_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route27_Text_BRIANSeen:
    .string "My team is ready for the next\nchallenge. Could it be you?$"

Route27_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route27_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
