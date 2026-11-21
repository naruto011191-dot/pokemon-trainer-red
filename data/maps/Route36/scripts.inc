@ Johto V4: Route36, geografia; nessuna storia o NPC
Route36_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route36_EventScript_Mark::
    trainerbattle_single TRAINER_ROUTE36_MARK, Route36_Text_MARKSeen, Route36_Text_MARKBeaten
    msgbox Route36_Text_MARKAfter, MSGBOX_AUTOCLOSE
    end

Route36_Text_MARKSeen:
    .string "I had a feeling someone would\nchallenge me here. Was it you?$"

Route36_Text_MARKBeaten:
    .string "I never saw that coming!$"

Route36_Text_MARKAfter:
    .string "Even a psychic can be surprised.$"
