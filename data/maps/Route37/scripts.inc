@ Johto V4: Route37, geografia; nessuna storia o NPC
Route37_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route37_EventScript_TwinAnn::
    trainerbattle_double TRAINER_ROUTE37_ANN_AND_ANNE, Route37_Text_ANN_AND_ANNESeen, Route37_Text_ANN_AND_ANNEBeaten, Route37_Text_NeedTwoPokemon
    msgbox Route37_Text_ANN_AND_ANNEAfter, MSGBOX_AUTOCLOSE
    end

Route37_EventScript_TwinAnne::
    trainerbattle_double TRAINER_ROUTE37_ANN_AND_ANNE, Route37_Text_ANN_AND_ANNESeen, Route37_Text_ANN_AND_ANNEBeaten, Route37_Text_NeedTwoPokemon
    msgbox Route37_Text_ANN_AND_ANNEAfter, MSGBOX_AUTOCLOSE
    end

Route37_Text_ANN_AND_ANNESeen:
    .string "We practice together.\nCan you take us both on?$"

Route37_Text_ANN_AND_ANNEBeaten:
    .string "You broke our winning streak!$"

Route37_Text_ANN_AND_ANNEAfter:
    .string "Let's try a different strategy next time.$"

Route37_Text_NeedTwoPokemon:
    .string "Bring two POKéMON that can battle.$"
