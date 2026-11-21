@ Johto V4: Route46, geografia; nessuna storia o NPC
Route46_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route46_EventScript_Bailey::
    trainerbattle_single TRAINER_ROUTE46_BAILEY, Route46_Text_BAILEYSeen, Route46_Text_BAILEYBeaten
    msgbox Route46_Text_BAILEYAfter, MSGBOX_AUTOCLOSE
    end

Route46_Text_BAILEYSeen:
    .string "My team has hiked every ledge here.\nWe still have energy for a battle!$"

Route46_Text_BAILEYBeaten:
    .string "You wore us out!$"

Route46_Text_BAILEYAfter:
    .string "We'll rest before the next climb.$"
