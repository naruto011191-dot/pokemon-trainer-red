Gate_NationalPark_MapScripts::
	.byte 0

Gate_NationalPark_EventScript_Attendant::
	lock
	faceplayer
	setvar VAR_0x8004, 0
	goto Gate_NationalPark_EventScript_Offer

Gate_NationalPark_EventScript_BAttendant::
	lock
	faceplayer
	setvar VAR_0x8004, 1
	goto Gate_NationalPark_EventScript_Offer

Gate_NationalPark_EventScript_Offer:
	goto_if_set FLAG_DAILY_BUG_CONTEST_COMPLETED, Gate_NationalPark_EventScript_AlreadyPlayed
	msgbox Gate_NationalPark_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Gate_NationalPark_EventScript_Decline
	msgbox Gate_NationalPark_Text_Rules, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Gate_NationalPark_EventScript_Decline
	copyvar VAR_0x8007, VAR_0x8004
	specialvar VAR_RESULT, StartBugContest
	goto_if_eq VAR_RESULT, 1, Gate_NationalPark_EventScript_UnfitLead
	goto_if_eq VAR_RESULT, 2, Gate_NationalPark_EventScript_NoBoxRoom
	goto_if_eq VAR_RESULT, 3, Gate_NationalPark_EventScript_NoBagRoom
	goto_if_eq VAR_0x8007, 1, Gate_NationalPark_EventScript_East
	warp MAP_NATIONAL_PARK_BUG_CONTEST, 10, 48
	waitstate
	end

Gate_NationalPark_EventScript_East:
	warp MAP_NATIONAL_PARK_BUG_CONTEST, 39, 19
	waitstate
	end

Gate_NationalPark_EventScript_AlreadyPlayed:
	msgbox Gate_NationalPark_Text_AlreadyPlayed, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_EventScript_UnfitLead:
	msgbox Gate_NationalPark_Text_UnfitLead, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_EventScript_NoBoxRoom:
	msgbox Gate_NationalPark_Text_NoBoxRoom, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_EventScript_NoBagRoom:
	msgbox Gate_NationalPark_Text_NoBagRoom, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_EventScript_Decline:
	msgbox Gate_NationalPark_Text_Decline, MSGBOX_DEFAULT
	release
	end

Gate_NationalPark_Text_Offer:
	.string "Would you like to enter the\n"
	.string "BUG-CATCHING CONTEST?$"

Gate_NationalPark_Text_Rules:
	.string "Use the first POKéMON in your\n"
	.string "party and 30 SPORT BALLS.\p"
	.string "You have eight minutes. Keep one\n"
	.string "Bug POKéMON for judging.\p"
	.string "Ready to enter?$"

Gate_NationalPark_Text_AlreadyPlayed:
	.string "You've already entered today.\n"
	.string "Come back another day.$"

Gate_NationalPark_Text_UnfitLead:
	.string "Put a POKéMON that can battle\n"
	.string "at the head of your party.$"

Gate_NationalPark_Text_NoBoxRoom:
	.string "Make room for your catch in a\n"
	.string "PC BOX before you enter.$"

Gate_NationalPark_Text_NoBagRoom:
	.string "Please make room in your BAG\n"
	.string "for 30 SPORT BALLS.$"

Gate_NationalPark_Text_Decline:
	.string "Come back whenever you are ready.$"

Route35NationalParkGate_EventScript_Policeman::
	msgbox Route35NationalParkGate_EventScript_Policeman_Text, MSGBOX_NPC
	end

Route35NationalParkGate_EventScript_Policeman_Text:
	.string "We hold BUG-CATCHING CONTESTS\nin the park. Try one sometime!$"

Route35NationalParkGate_EventScript_BC1::
	msgbox Route35NationalParkGate_EventScript_BC1_Text, MSGBOX_NPC
	end

Route35NationalParkGate_EventScript_BC1_Text:
	.string "When is the next contest?$"

Route35NationalParkGate_EventScript_BC2::
	msgbox Route35NationalParkGate_EventScript_BC2_Text, MSGBOX_NPC
	end

Route35NationalParkGate_EventScript_BC2_Text:
	.string "I caught a huge SCYTHER here!$"

Route35NationalParkGate_EventScript_Rocker::
	msgbox Route35NationalParkGate_EventScript_Rocker_Text, MSGBOX_NPC
	end

Route35NationalParkGate_EventScript_Rocker_Text:
	.string "I saw a DARK-type bird in the\npark last night!$"

Route35NationalParkGate_EventScript_Beauty::
	msgbox Route35NationalParkGate_EventScript_Beauty_Text, MSGBOX_NPC
	end

Route35NationalParkGate_EventScript_Beauty_Text:
	.string "He always does well in the contest!$"
