@ Johto V4: Route44, geografia; nessuna storia o NPC
Route44_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route44_EventScript_Vance::
    trainerbattle_single TRAINER_ROUTE44_VANCE, Route44_Text_VANCESeen, Route44_Text_VANCEBeaten
    specialvar VAR_RESULT, ShouldTryRematchBattle
    goto_if_eq VAR_RESULT, TRUE, Route44_EventScript_VanceRematch
    msgbox Route44_Text_VANCEAfter, MSGBOX_AUTOCLOSE
    end

Route44_EventScript_VanceRematch::
    trainerbattle_rematch TRAINER_ROUTE44_VANCE, Route44_Text_VANCESeen, Route44_Text_VANCEBeaten
    msgbox Route44_Text_VANCEAfter, MSGBOX_AUTOCLOSE
    end

Route44_Text_VANCESeen:
    .string "My bird POKéMON train over this water.\nSee how well they can maneuver!$"

Route44_Text_VANCEBeaten:
    .string "You brought my team down to earth!$"

Route44_Text_VANCEAfter:
    .string "They'll be back in the air soon.$"

Route44_EventScript_Wilton::
    trainerbattle_single TRAINER_ROUTE44_WILTON, Route44_Text_WILTONSeen, Route44_Text_ExtraTrainersDefeat
    msgbox Route44_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route44_Text_WILTONSeen:
    .string "I have had good luck fishing\nhere. Let us see how yours holds.$"

Route44_EventScript_Zach::
    trainerbattle_single TRAINER_ROUTE44_ZACH, Route44_Text_ZACHSeen, Route44_Text_ExtraTrainersDefeat
    msgbox Route44_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route44_Text_ZACHSeen:
    .string "My POKéMON and I came out here\nfor a bit of practice.$"

Route44_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route44_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
