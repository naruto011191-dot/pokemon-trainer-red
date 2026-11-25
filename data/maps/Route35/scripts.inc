@ Johto V4: Route35, geografia; nessuna storia o NPC
Route35_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route35_EventScript_CamperIvan::
    trainerbattle_single TRAINER_ROUTE35_IVAN, Route35_Text_IVANSeen, Route35_Text_IVANBeaten
    msgbox Route35_Text_IVANAfter, MSGBOX_AUTOCLOSE
    end

Route35_Text_IVANSeen:
    .string "My team and I have been camping\nright here. How about a battle?$"

Route35_Text_IVANBeaten:
    .string "Time to rethink my camp training!$"

Route35_Text_IVANAfter:
    .string "The next trail will be good practice.$"

Route35_EventScript_JugglerIrwin::
    trainerbattle_single TRAINER_ROUTE35_IRWIN, Route35_Text_IRWINSeen, Route35_Text_ExtraTrainersDefeat
    msgbox Route35_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route35_Text_IRWINSeen:
    .string "Watch closely. I have a few\ntricks to show your team!$"

Route35_EventScript_BirdKeeperBryan::
    trainerbattle_single TRAINER_ROUTE35_BRYAN, Route35_Text_BRYANSeen, Route35_Text_ExtraTrainersDefeat
    specialvar VAR_RESULT, ShouldTryRematchBattle
    goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_BirdKeeperBryanRematch
    msgbox Route35_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route35_EventScript_BirdKeeperBryanRematch::
    trainerbattle_rematch TRAINER_ROUTE35_BRYAN, Route35_Text_BRYANSeen, Route35_Text_ExtraTrainersDefeat
    msgbox Route35_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route35_Text_BRYANSeen:
    .string "A clear sky gives my birds room\nto try out their best moves.$"

Route35_EventScript_CamperElliot::
    trainerbattle_single TRAINER_ROUTE35_ELLIOT, Route35_Text_ELLIOTSeen, Route35_Text_ExtraTrainersDefeat
    specialvar VAR_RESULT, ShouldTryRematchBattle
    goto_if_eq VAR_RESULT, TRUE, Route35_EventScript_CamperElliotRematch
    msgbox Route35_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route35_EventScript_CamperElliotRematch::
    trainerbattle_rematch TRAINER_ROUTE35_ELLIOT, Route35_Text_ELLIOTSeen, Route35_Text_ExtraTrainersDefeat
    msgbox Route35_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route35_Text_ELLIOTSeen:
    .string "My team stays sharp on the trail.\nHow about a practice match?$"

Route35_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route35_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
