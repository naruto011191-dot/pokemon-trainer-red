@ Johto World LAB V2C: mappa geografica di test, senza NPC
Route39_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route39_EventScript_Norman::
    trainerbattle_single TRAINER_ROUTE39_NORMAN, Route39_Text_NORMANSeen, Route39_Text_NORMANBeaten
    specialvar VAR_RESULT, ShouldTryRematchBattle
    goto_if_eq VAR_RESULT, TRUE, Route39_EventScript_NormanRematch
    msgbox Route39_Text_NORMANAfter, MSGBOX_AUTOCLOSE
    end

Route39_EventScript_NormanRematch::
    trainerbattle_rematch TRAINER_ROUTE39_NORMAN, Route39_Text_NORMANSeen, Route39_Text_NORMANBeaten
    msgbox Route39_Text_NORMANAfter, MSGBOX_AUTOCLOSE
    end

Route39_Text_NORMANSeen:
    .string "The farm is quiet today.\nShall we have a battle?$"

Route39_Text_NORMANBeaten:
    .string "You kept me guessing!$"

Route39_Text_NORMANAfter:
    .string "The quiet helps me concentrate.$"

Route39_EventScript_Eugene::
    trainerbattle_single TRAINER_ROUTE39_EUGENE, Route39_Text_EUGENESeen, Route39_Text_ExtraTrainersDefeat
    msgbox Route39_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route39_Text_EUGENESeen:
    .string "I just got back on dry land.\nHow about a battle to warm up?$"

Route39_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route39_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
