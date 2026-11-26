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
    goto_if_defeated TRAINER_JOHTO_LEADER_PRYCE, MahoganyTown_Gym_EventScript_Pryce_Defeated
    release
    end

MahoganyTown_Gym_EventScript_Pryce_Defeated::
    goto_if_set FLAG_GOT_JOHTO_PRYCE_RARE_CANDY, MahoganyTown_Gym_EventScript_Pryce_PostReward
    giveitem ITEM_RARE_CANDY
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_GOT_JOHTO_PRYCE_RARE_CANDY

MahoganyTown_Gym_EventScript_Pryce_PostReward:
    msgbox MahoganyTown_Gym_EventScript_Pryce_After, MSGBOX_DEFAULT
    release
    end

MahoganyTown_Gym_EventScript_Pryce_Challenge:
    .string "I'm PRYCE, the GYM LEADER.\p"
    .string "My team is ready. Let's battle!$"

MahoganyTown_Gym_EventScript_Pryce_BattleEnd:
    .string "That was a fine battle!$"

MahoganyTown_Gym_EventScript_Pryce_After:
    .string "Well battled, {PLAYER}!\p"
    .string "My favorite move is HAIL.\n"
    .string "I feel at home in the cold.$"

MahoganyTown_Gym_EventScript_Ronald::
	trainerbattle_single TRAINER_MAHOGANY_GYM_RONALD, MahoganyTown_Gym_Text_BoarderRonaldSeen, MahoganyTown_Gym_Text_BoarderRonaldBeaten
	msgbox MahoganyTown_Gym_Text_BoarderRonaldAfter, MSGBOX_AUTOCLOSE
	end

MahoganyTown_Gym_EventScript_Douglas::
	trainerbattle_single TRAINER_MAHOGANY_GYM_DOUGLAS, MahoganyTown_Gym_Text_BoarderDouglasSeen, MahoganyTown_Gym_Text_BoarderDouglasBeaten
	msgbox MahoganyTown_Gym_Text_BoarderDouglasAfter, MSGBOX_AUTOCLOSE
	end

MahoganyTown_Gym_EventScript_Brad::
	trainerbattle_single TRAINER_MAHOGANY_GYM_BRAD, MahoganyTown_Gym_Text_BoarderBradSeen, MahoganyTown_Gym_Text_BoarderBradBeaten
	msgbox MahoganyTown_Gym_Text_BoarderBradAfter, MSGBOX_AUTOCLOSE
	end
