NationalPark_BugContest_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NationalPark_UpdateDayNight
	.byte 0

NationalPark_BugContest_EventScript_Attendant::
	lock
	faceplayer
	goto BugContest_EventScript_RetirePrompt

BugContest_EventScript_Retire::
	lockall
BugContest_EventScript_RetirePrompt:
	msgbox BugContest_Text_Retire, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, BugContest_EventScript_Finish
	releaseall
	end

BugContest_EventScript_Finish::
	lockall
	msgbox BugContest_Text_Finished, MSGBOX_DEFAULT
	closemessage
	specialvar VAR_RESULT, ShowBugContestCatches
	goto_if_eq VAR_RESULT, 0, BugContest_EventScript_NoCatch
BugContest_EventScript_ChooseCatch:
	msgbox BugContest_Text_ChooseCatch, MSGBOX_DEFAULT
	closemessage
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, BugContest_EventScript_ChooseCatch
	lockall
	specialvar VAR_RESULT, JudgeBugContestCatch
	goto_if_eq VAR_RESULT, 0, BugContest_EventScript_NoRoom
	copyvar VAR_TEMP_2, VAR_0x8005
	copyvar VAR_TEMP_3, VAR_RESULT
	call_if_eq VAR_TEMP_3, 1, BugContest_EventScript_First
	call_if_eq VAR_TEMP_3, 2, BugContest_EventScript_Second
	call_if_eq VAR_TEMP_3, 3, BugContest_EventScript_Third
	checkitemspace VAR_TEMP_2
	goto_if_eq VAR_RESULT, FALSE, BugContest_EventScript_PrizeToPC
	giveitem VAR_TEMP_2
	goto BugContest_EventScript_Exit

BugContest_EventScript_PrizeToPC:
	addpcitem VAR_TEMP_2
	call_if_eq VAR_RESULT, TRUE, BugContest_EventScript_PrizeStored
	call_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	goto BugContest_EventScript_Exit

BugContest_EventScript_PrizeStored:
	msgbox BugContest_Text_PrizeStored, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

BugContest_EventScript_Forfeit::
	lockall
	msgbox BugContest_Text_Forfeit, MSGBOX_DEFAULT
	goto BugContest_EventScript_End

BugContest_EventScript_NoCatch:
	msgbox BugContest_Text_NoCatch, MSGBOX_DEFAULT
	goto BugContest_EventScript_End

BugContest_EventScript_NoRoom:
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	goto BugContest_EventScript_End

BugContest_EventScript_Exit:
	msgbox BugContest_Text_CatchStored, MSGBOX_DEFAULT
BugContest_EventScript_End:
	closemessage
	setflag FLAG_DAILY_BUG_CONTEST_COMPLETED
	specialvar VAR_RESULT, EndBugContest
	goto_if_eq VAR_RESULT, TRUE, BugContest_EventScript_ExitEast
	warp MAP_GATE_NATIONAL_PARK, 7, 3
	waitstate
	end

BugContest_EventScript_ExitEast:
	warp MAP_GATE_NATIONAL_PARK, 35, 7
	waitstate
	end

BugContest_EventScript_First:
	msgbox BugContest_Text_First, MSGBOX_DEFAULT
	return

BugContest_EventScript_Second:
	msgbox BugContest_Text_Second, MSGBOX_DEFAULT
	return

BugContest_EventScript_Third:
	msgbox BugContest_Text_Third, MSGBOX_DEFAULT
	return

BugContest_Text_Retire:
	.string "Finish the contest and have\n"
	.string "your catch judged now?$"

BugContest_Text_Finished:
	.string "The BUG-CATCHING CONTEST is over!$"

BugContest_Text_ChooseCatch:
	.string "Choose one POKéMON you caught\n"
	.string "to keep and enter for judging.$"

BugContest_Text_NoCatch:
	.string "You didn't catch a POKéMON.\n"
	.string "We'll return your party now.$"

BugContest_Text_Forfeit:
	.string "You're out of POKéMON that can\n"
	.string "battle. Your contest is over.$"

BugContest_Text_First:
	.string "Your {STR_VAR_1} took first place!$"

BugContest_Text_Second:
	.string "Your {STR_VAR_1} took second place!$"

BugContest_Text_Third:
	.string "Your {STR_VAR_1} took third place!$"

BugContest_Text_CatchStored:
	.string "Your catch was sent to the PC.\n"
	.string "Here are your other POKéMON.$"

BugContest_Text_PrizeStored:
	.string "Your BAG is full, so your prize\n"
	.string "was sent to your PC.$"

NationalPark_BugContest_EventScript_BC1::
	msgbox NationalPark_BugContest_EventScript_BC1_Text, MSGBOX_NPC
	end

NationalPark_BugContest_EventScript_BC1_Text:
	.string "I am looking for a rare Bug\nPOKéMON today.$"

NationalPark_BugContest_EventScript_BC2::
	msgbox NationalPark_BugContest_EventScript_BC2_Text, MSGBOX_NPC
	end

NationalPark_BugContest_EventScript_BC2_Text:
	.string "A sleeping POKéMON is easier to catch.$"

NationalPark_BugContest_EventScript_Belinda::
	msgbox NationalPark_BugContest_EventScript_Belinda_Text, MSGBOX_NPC
	end

NationalPark_BugContest_EventScript_Belinda_Text:
	.string "I am aiming for first place!\nSee you at the judging.$"

NationalPark_BugContest_EventScript_Boy::
	msgbox NationalPark_BugContest_EventScript_Boy_Text, MSGBOX_NPC
	end

NationalPark_BugContest_EventScript_Boy_Text:
	.string "Weaken the POKéMON before\nyou throw a ball!$"
