BattleNet_EventScript_Terminal::
	lock
	specialvar VAR_RESULT, HasJohtoBattleNetAccess
	goto_if_eq VAR_RESULT, FALSE, BattleNet_TerminalLocked
	playse SE_PC_ON
	msgbox BattleNet_Text_Welcome, MSGBOX_DEFAULT

BattleNet_TerminalMenu:
	closemessage
	multichoice 0, 0, MULTI_BNET_SIM_MENU, FALSE
	switch VAR_RESULT
	case 0, BattleNet_TypePage1
	case 1, BattleNet_LeaderPage1
	release
	end

BattleNet_TerminalLocked:
	msgbox BattleNet_Text_Locked, MSGBOX_DEFAULT
	release
	end

BattleNet_TypePage1:
	multichoice 0, 0, MULTI_BNET_TYPE_1, FALSE
	goto_if_eq VAR_RESULT, 6, BattleNet_TypePage2
	goto_if_ge VAR_RESULT, 7, BattleNet_TerminalMenu
	copyvar VAR_0x8005, VAR_RESULT
	goto BattleNet_StartType

BattleNet_TypePage2:
	multichoice 0, 0, MULTI_BNET_TYPE_2, FALSE
	goto_if_eq VAR_RESULT, 6, BattleNet_TypePage3
	goto_if_ge VAR_RESULT, 7, BattleNet_TerminalMenu
	copyvar VAR_0x8005, VAR_RESULT
	addvar VAR_0x8005, 6
	goto BattleNet_StartType

BattleNet_TypePage3:
	multichoice 0, 0, MULTI_BNET_TYPE_3, FALSE
	goto_if_eq VAR_RESULT, 6, BattleNet_TypePage1
	goto_if_ge VAR_RESULT, 7, BattleNet_TerminalMenu
	copyvar VAR_0x8005, VAR_RESULT
	addvar VAR_0x8005, 12

BattleNet_StartType:
	setvar VAR_0x8004, 0
	call BattleNet_Run
	goto_if_eq VAR_RESULT, 0, BattleNet_CannotStart
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, BattleNet_Lost
	call BattleNet_GivePrize
	goto BattleNet_PlayAgain

BattleNet_LeaderPage1:
	multichoice 0, 0, MULTI_BNET_LEADER_J1, FALSE
	goto_if_eq VAR_RESULT, 4, BattleNet_LeaderPage2
	goto_if_ge VAR_RESULT, 5, BattleNet_TerminalMenu
	copyvar VAR_0x8005, VAR_RESULT
	goto BattleNet_StartLeader

BattleNet_LeaderPage2:
	multichoice 0, 0, MULTI_BNET_LEADER_J2, FALSE
	goto_if_eq VAR_RESULT, 4, BattleNet_LeaderPage1
	goto_if_ge VAR_RESULT, 5, BattleNet_TerminalMenu
	copyvar VAR_0x8005, VAR_RESULT
	addvar VAR_0x8005, 4

BattleNet_StartLeader:
	setvar VAR_0x8004, 1
	call BattleNet_Run
	goto_if_eq VAR_RESULT, 0, BattleNet_CannotStart
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, BattleNet_Lost
	call BattleNet_GivePrize
	goto BattleNet_PlayAgain

BattleNet_Run:
	specialvar VAR_RESULT, StartJohtoBattleNet
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	return

BattleNet_CannotStart:
	msgbox BattleNet_Text_CannotStart, MSGBOX_DEFAULT
	goto BattleNet_TerminalMenu

BattleNet_GivePrize:
	msgbox BattleNet_Text_Won, MSGBOX_DEFAULT
	specialvar VAR_0x8008, ColosseumRewards_RollItem
	giveitem VAR_0x8008, 1
	goto_if_eq VAR_RESULT, FALSE, BattleNet_PrizeBagFull
	return

BattleNet_PrizeBagFull:
	msgbox BattleNet_Text_PrizeBagFull, MSGBOX_DEFAULT
	return

BattleNet_Lost:
	msgbox BattleNet_Text_Lost, MSGBOX_DEFAULT

BattleNet_PlayAgain:
	msgbox BattleNet_Text_PlayAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, BattleNet_TerminalMenu
	release
	end

BattleNet_Text_Welcome:
	.string "JOHTO BATTLE NET is ready.\p"
	.string "Earn EXP and prizes in\n"
	.string "simulated battles. We heal your\l"
	.string "team before and after each match.$"

BattleNet_Text_Locked:
	.string "JOHTO BATTLE NET is locked.\p"
	.string "Collect all eight JOHTO BADGES\n"
	.string "to unlock the terminal.$"

BattleNet_Text_CannotStart:
	.string "The simulation could not start.\n"
	.string "Check your party and try again.$"

BattleNet_Text_Won:
	.string "You won the simulation!$"

BattleNet_Text_PrizeBagFull:
	.string "Your BAG is full. The battle prize\n"
	.string "could not be added.$"

BattleNet_Text_Lost:
	.string "The simulation is over. Your team\n"
	.string "has been healed. Better luck next time!$"

BattleNet_Text_PlayAgain:
	.string "Run another simulation?$"
