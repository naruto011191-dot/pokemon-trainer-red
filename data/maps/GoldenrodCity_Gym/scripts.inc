@ Johto V4: GoldenrodCity_Gym, geografia; nessuna storia o NPC
GoldenrodCity_Gym_MapScripts::
    .byte 0

GoldenrodCity_Gym_EventScript_Whitney::
    lock
    faceplayer
    goto_if_defeated TRAINER_JOHTO_LEADER_WHITNEY, GoldenrodCity_Gym_EventScript_Whitney_Defeated
    msgbox GoldenrodCity_Gym_EventScript_Whitney_Challenge, MSGBOX_DEFAULT
    closemessage
    trainerbattle_no_intro TRAINER_JOHTO_LEADER_WHITNEY, GoldenrodCity_Gym_EventScript_Whitney_BattleEnd
    release
    end

GoldenrodCity_Gym_EventScript_Whitney_Defeated::
    msgbox GoldenrodCity_Gym_EventScript_Whitney_After, MSGBOX_DEFAULT
    release
    end

GoldenrodCity_Gym_EventScript_Whitney_Challenge:
    .string "I'm WHITNEY, the GYM LEADER.\p"
    .string "My team is ready. Let's battle!$"

GoldenrodCity_Gym_EventScript_Whitney_BattleEnd:
    .string "That was a fine battle!$"

GoldenrodCity_Gym_EventScript_Whitney_After:
    .string "You earned that win.\n"
    .string "Well battled, {PLAYER}!$"
