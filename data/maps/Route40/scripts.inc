@ Johto World LAB 3A: Route40 geografica, nessun NPC
Route40_MapScripts::
    .byte 0

Route40_EventScript_Simon::
    trainerbattle_single TRAINER_ROUTE40_SIMON, Route40_Text_SIMONSeen, Route40_Text_SIMONBeaten
    msgbox Route40_Text_SIMONAfter, MSGBOX_AUTOCLOSE
    end

Route40_Text_SIMONSeen:
    .string "I've been swimming along the coast.\nLet's see how your team does out here!$"

Route40_Text_SIMONBeaten:
    .string "You're right at home on the water!$"

Route40_Text_SIMONAfter:
    .string "I'll swim another lap before I head in.$"

Route40_EventScript_Paula::
    trainerbattle_single TRAINER_ROUTE40_PAULA, Route40_Text_PAULASeen, Route40_Text_ExtraTrainersDefeat
    msgbox Route40_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route40_Text_PAULASeen:
    .string "You made it out here! Can your\nteam keep up in a battle?$"

Route40_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route40_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
