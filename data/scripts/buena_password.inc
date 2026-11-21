BuenaPassword_EventScript_PrizeDesk::
	lock
	faceplayer
	specialvar VAR_RESULT, BuenaPassword_PrepareQuiz
	goto_if_eq VAR_RESULT, BUENA_QUIZ_ALREADY_CLAIMED, BuenaPassword_AlreadyClaimed
	goto_if_eq VAR_RESULT, BUENA_QUIZ_PENDING_PRIZE, BuenaPassword_TryPrize
	goto_if_eq VAR_RESULT, BUENA_QUIZ_READY, BuenaPassword_Quiz
	msgbox BuenaPassword_Text_Listen, MSGBOX_DEFAULT
	release
	end

BuenaPassword_Quiz:
	msgbox BuenaPassword_Text_Question, MSGBOX_DEFAULT
	dynmultichoice 1, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, BuenaPassword_Option1, BuenaPassword_Option2, BuenaPassword_Option3
	specialvar VAR_RESULT, BuenaPassword_CheckAnswer
	goto_if_eq VAR_RESULT, BUENA_ANSWER_CORRECT, BuenaPassword_Correct
	goto_if_eq VAR_RESULT, BUENA_ANSWER_CANCEL, BuenaPassword_Cancel
	goto_if_eq VAR_RESULT, BUENA_ANSWER_EXPIRED, BuenaPassword_Expired
	msgbox BuenaPassword_Text_Wrong, MSGBOX_DEFAULT
	release
	end

BuenaPassword_Correct:
	msgbox BuenaPassword_Text_Correct, MSGBOX_DEFAULT
BuenaPassword_TryPrize:
	specialvar VAR_RESULT, BuenaPassword_GivePrize
	goto_if_eq VAR_RESULT, BUENA_PRIZE_ALREADY_CLAIMED, BuenaPassword_AlreadyClaimed
	goto_if_eq VAR_RESULT, BUENA_PRIZE_NOT_ELIGIBLE, BuenaPassword_Expired
	goto_if_eq VAR_RESULT, BUENA_PRIZE_BAG_FULL, BuenaPassword_BagFull
	@ The native special already added the item. Only display the standard message.
	copyvar VAR_0x8006, VAR_0x8000
	setvar VAR_0x8001, 1
	setvar VAR_0x8007, TRUE
	call EventScript_ObtainItemMessage
	msgbox BuenaPassword_Text_Enjoy, MSGBOX_DEFAULT
	release
	end

BuenaPassword_AlreadyClaimed:
	msgbox BuenaPassword_Text_Claimed, MSGBOX_DEFAULT
	release
	end

BuenaPassword_BagFull:
	msgbox BuenaPassword_Text_Full, MSGBOX_DEFAULT
	release
	end

BuenaPassword_Expired:
	msgbox BuenaPassword_Text_Expired, MSGBOX_DEFAULT
	release
	end

BuenaPassword_Cancel:
	msgbox BuenaPassword_Text_Cancel, MSGBOX_DEFAULT
	release
	end

BuenaPassword_Option1:
	.string "{STR_VAR_1}$"
BuenaPassword_Option2:
	.string "{STR_VAR_2}$"
BuenaPassword_Option3:
	.string "{STR_VAR_3}$"

BuenaPassword_Text_Listen:
	.string "Welcome to our radio prize desk!\p"
	.string "Listen to BUENA'S PASSWORD on\n"
	.string "your POKéNAV PLUS today.\p"
	.string "Wait until you hear the password,\n"
	.string "then come and tell me!\p"
	.string "One correct answer earns a prize,\n"
	.string "once a day!$"
BuenaPassword_Text_Question:
	.string "Did you catch today's broadcast?\n"
	.string "What was BUENA's password?$"
BuenaPassword_Text_Wrong:
	.string "Sorry, that wasn't today's word.\n"
	.string "Listen again and come back!$"
BuenaPassword_Text_Correct:
	.string "That's right! You were listening!\n"
	.string "Here's your prize.$"
BuenaPassword_Text_Enjoy:
	.string "Enjoy your prize!\n"
	.string "Tune in again tomorrow!$"
BuenaPassword_Text_Claimed:
	.string "You've collected today's prize.\n"
	.string "Come back after tomorrow's show!$"
BuenaPassword_Text_Full:
	.string "Your BAG has no room for the prize.\p"
	.string "Make some room and return today.\n"
	.string "I'll keep this prize for you!$"
BuenaPassword_Text_Expired:
	.string "The daily password has changed.\n"
	.string "Listen to today's show and return!$"
BuenaPassword_Text_Cancel:
	.string "No hurry! Listen to the show,\n"
	.string "then tell me when you're ready.$"
