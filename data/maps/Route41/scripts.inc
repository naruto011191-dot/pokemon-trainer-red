@ Johto World LAB 3B: Route41 geografica, nessun NPC
Route41_MapScripts::
    .byte 0

Route41_EventScript_Kaylee::
    trainerbattle_single TRAINER_ROUTE41_KAYLEE, Route41_Text_KAYLEESeen, Route41_Text_KAYLEEBeaten
    msgbox Route41_Text_KAYLEEAfter, MSGBOX_AUTOCLOSE
    end

Route41_Text_KAYLEESeen:
    .string "The current is strong today.\nThink your team can keep up?$"

Route41_Text_KAYLEEBeaten:
    .string "You handled that current just fine!$"

Route41_Text_KAYLEEAfter:
    .string "Take a break on shore if you need one.$"

Route41_EventScript_George::
    trainerbattle_single TRAINER_ROUTE41_GEORGE, Route41_Text_GEORGESeen, Route41_Text_ExtraTrainersDefeat
    msgbox Route41_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route41_Text_GEORGESeen:
    .string "I train in these waters every day.\nShow me what you can do out here.$"

Route41_EventScript_Charlie::
    trainerbattle_single TRAINER_ROUTE41_CHARLIE, Route41_Text_CHARLIESeen, Route41_Text_ExtraTrainersDefeat
    msgbox Route41_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route41_Text_CHARLIESeen:
    .string "There is more to swimming than\nspeed. Let me show you.$"

Route41_EventScript_Kara::
    trainerbattle_single TRAINER_ROUTE41_KARA, Route41_Text_KARASeen, Route41_Text_ExtraTrainersDefeat
    msgbox Route41_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route41_Text_KARASeen:
    .string "Let us make this a good battle\nbefore the tide turns.$"

Route41_EventScript_Kirk::
    trainerbattle_single TRAINER_ROUTE41_KIRK, Route41_Text_KIRKSeen, Route41_Text_ExtraTrainersDefeat
    msgbox Route41_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route41_Text_KIRKSeen:
    .string "I was looking for a training\npartner. A battle will do!$"

Route41_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route41_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
