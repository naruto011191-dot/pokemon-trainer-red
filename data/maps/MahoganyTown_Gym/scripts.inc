@ Johto V4: MahoganyTown_Gym, geografia; nessuna storia o NPC
MahoganyTown_Gym_MapScripts::
    .byte 0

MahoganyTown_Gym_EventScript_Pryce::
    lock
    faceplayer
    goto_if_defeated TRAINER_JOHTO_LEADER_PRYCE, MahoganyTown_Gym_EventScript_Pryce_Defeated
    msgbox MahoganyTown_Gym_EventScript_Pryce_Challenge, MSGBOX_DEFAULT
    closemessage
    trainerbattle_no_intro TRAINER_JOHTO_LEADER_PRYCE, MahoganyTown_Gym_EventScript_Pryce_BattleEnd
    release
    end

MahoganyTown_Gym_EventScript_Pryce_Defeated::
    msgbox MahoganyTown_Gym_EventScript_Pryce_After, MSGBOX_DEFAULT
    release
    end

MahoganyTown_Gym_EventScript_Pryce_Challenge:
    .string "I'm PRYCE, the GYM LEADER.\p"
    .string "My team is ready. Let's battle!$"

MahoganyTown_Gym_EventScript_Pryce_BattleEnd:
    .string "That was a fine battle!$"

MahoganyTown_Gym_EventScript_Pryce_After:
    .string "You earned that win.\n"
    .string "Well battled, {PLAYER}!$"
