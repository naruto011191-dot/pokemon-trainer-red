@ Johto World LAB 3A: Route38 geografica, nessun NPC
Route38_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route38_EventScript_Dana::
    trainerbattle_single TRAINER_ROUTE38_DANA, Route38_Text_DANASeen, Route38_Text_DANABeaten
    specialvar VAR_RESULT, ShouldTryRematchBattle
    goto_if_eq VAR_RESULT, TRUE, Route38_EventScript_DanaRematch
    msgbox Route38_Text_DANAAfter, MSGBOX_AUTOCLOSE
    end

Route38_EventScript_DanaRematch::
    trainerbattle_rematch TRAINER_ROUTE38_DANA, Route38_Text_DANASeen, Route38_Text_DANABeaten
    msgbox Route38_Text_DANAAfter, MSGBOX_AUTOCLOSE
    end

Route38_Text_DANASeen:
    .string "We've been training all afternoon.\nWant to see what we learned?$"

Route38_Text_DANABeaten:
    .string "You read every move!$"

Route38_Text_DANAAfter:
    .string "Time to practice a few new moves.$"

Route38_EventScript_Toby::
    trainerbattle_single TRAINER_ROUTE38_TOBY, Route38_Text_TOBYSeen, Route38_Text_ExtraTrainersDefeat
    msgbox Route38_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route38_Text_TOBYSeen:
    .string "Hear that? My birds know it is\ntime to battle.$"

Route38_EventScript_Valerie::
    trainerbattle_single TRAINER_ROUTE38_VALERIE, Route38_Text_VALERIESeen, Route38_Text_ExtraTrainersDefeat
    msgbox Route38_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route38_Text_VALERIESeen:
    .string "My team has been waiting for a\ngood challenge. Are you up for it?$"

Route38_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route38_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
