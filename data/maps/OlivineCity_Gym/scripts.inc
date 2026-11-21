@ Johto V4: OlivineCity_Gym, geografia; nessuna storia o NPC
OlivineCity_Gym_MapScripts::
    .byte 0

OlivineCity_Gym_EventScript_Jasmine::
    lock
    faceplayer
    goto_if_defeated TRAINER_JOHTO_LEADER_JASMINE, OlivineCity_Gym_EventScript_Jasmine_Defeated
    msgbox OlivineCity_Gym_EventScript_Jasmine_Challenge, MSGBOX_DEFAULT
    closemessage
    trainerbattle_no_intro TRAINER_JOHTO_LEADER_JASMINE, OlivineCity_Gym_EventScript_Jasmine_BattleEnd
    release
    end

OlivineCity_Gym_EventScript_Jasmine_Defeated::
    msgbox OlivineCity_Gym_EventScript_Jasmine_After, MSGBOX_DEFAULT
    release
    end

OlivineCity_Gym_EventScript_Jasmine_Challenge:
    .string "I'm JASMINE, the GYM LEADER.\p"
    .string "My team is ready. Let's battle!$"

OlivineCity_Gym_EventScript_Jasmine_BattleEnd:
    .string "That was a fine battle!$"

OlivineCity_Gym_EventScript_Jasmine_After:
    .string "You earned that win.\n"
    .string "Well battled, {PLAYER}!$"
