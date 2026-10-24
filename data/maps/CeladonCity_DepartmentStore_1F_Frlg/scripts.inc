CeladonCity_DepartmentStore_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CallGiftDeliveryman_OnLoad
	.byte 0

CeladonCity_DepartmentStore_1F_EventScript_Receptionist::
	msgbox CeladonCity_DepartmentStore_1F_Text_WelcomeToDeptStore, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_1F_EventScript_LayoutSign::
	msgbox CeladonCity_DepartmentStore_1F_Text_FloorDescriptions, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_1F_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_1F_Text_ServiceCounter, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_1F_Text_WelcomeToDeptStore::
	.string "Hello!\n"
	.string "Welcome to CELADON DEPT. STORE.\p"
	.string "The board on the right describes\n"
	.string "the store layout.$"

CeladonCity_DepartmentStore_1F_Text_FloorDescriptions::
	.string "1F: SERVICE COUNTER\p"
	.string "2F: TRAINER'S MARKET\p"
	.string "3F: TV GAME SHOP\p"
	.string "4F: WISE MAN GIFTS\p"
	.string "5F: DRUGSTORE\p"
	.string "ROOFTOP SQUARE: VENDING MACHINES$"

CeladonCity_DepartmentStore_1F_Text_ServiceCounter::
	.string "1F: SERVICE COUNTER$"


@ Trainer Red: daily radio password desk, right-hand clerk at (7, 10).
CeladonCity_DepartmentStore_1F_EventScript_RadioPassword::
	lock
	faceplayer
	specialvar VAR_RESULT, BuenaPassword_PrepareQuiz
	goto_if_eq VAR_RESULT, BUENA_QUIZ_ALREADY_CLAIMED, CeladonCity_DepartmentStore_1F_Buena_AlreadyClaimed
	goto_if_eq VAR_RESULT, BUENA_QUIZ_PENDING_PRIZE, CeladonCity_DepartmentStore_1F_Buena_TryPrize
	goto_if_eq VAR_RESULT, BUENA_QUIZ_READY, CeladonCity_DepartmentStore_1F_Buena_Quiz
	msgbox CeladonCity_DepartmentStore_1F_Buena_Text_Listen, MSGBOX_DEFAULT
	release
	end

CeladonCity_DepartmentStore_1F_Buena_Quiz:
	msgbox CeladonCity_DepartmentStore_1F_Buena_Text_Question, MSGBOX_DEFAULT
	dynmultichoice 1, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, CeladonCity_DepartmentStore_1F_Buena_Option1, CeladonCity_DepartmentStore_1F_Buena_Option2, CeladonCity_DepartmentStore_1F_Buena_Option3
	specialvar VAR_RESULT, BuenaPassword_CheckAnswer
	goto_if_eq VAR_RESULT, BUENA_ANSWER_CORRECT, CeladonCity_DepartmentStore_1F_Buena_Correct
	goto_if_eq VAR_RESULT, BUENA_ANSWER_CANCEL, CeladonCity_DepartmentStore_1F_Buena_Cancel
	goto_if_eq VAR_RESULT, BUENA_ANSWER_EXPIRED, CeladonCity_DepartmentStore_1F_Buena_Expired
	msgbox CeladonCity_DepartmentStore_1F_Buena_Text_Wrong, MSGBOX_DEFAULT
	release
	end

CeladonCity_DepartmentStore_1F_Buena_Correct:
	msgbox CeladonCity_DepartmentStore_1F_Buena_Text_Correct, MSGBOX_DEFAULT
CeladonCity_DepartmentStore_1F_Buena_TryPrize:
	specialvar VAR_RESULT, BuenaPassword_GivePrize
	goto_if_eq VAR_RESULT, BUENA_PRIZE_ALREADY_CLAIMED, CeladonCity_DepartmentStore_1F_Buena_AlreadyClaimed
	goto_if_eq VAR_RESULT, BUENA_PRIZE_NOT_ELIGIBLE, CeladonCity_DepartmentStore_1F_Buena_Expired
	goto_if_eq VAR_RESULT, BUENA_PRIZE_BAG_FULL, CeladonCity_DepartmentStore_1F_Buena_BagFull
	@ The native special already added the item. Only display the standard message.
	copyvar VAR_0x8006, VAR_0x8000
	setvar VAR_0x8001, 1
	setvar VAR_0x8007, TRUE
	call EventScript_ObtainItemMessage
	msgbox CeladonCity_DepartmentStore_1F_Buena_Text_Enjoy, MSGBOX_DEFAULT
	release
	end

CeladonCity_DepartmentStore_1F_Buena_AlreadyClaimed:
	msgbox CeladonCity_DepartmentStore_1F_Buena_Text_Claimed, MSGBOX_DEFAULT
	release
	end

CeladonCity_DepartmentStore_1F_Buena_BagFull:
	msgbox CeladonCity_DepartmentStore_1F_Buena_Text_Full, MSGBOX_DEFAULT
	release
	end

CeladonCity_DepartmentStore_1F_Buena_Expired:
	msgbox CeladonCity_DepartmentStore_1F_Buena_Text_Expired, MSGBOX_DEFAULT
	release
	end

CeladonCity_DepartmentStore_1F_Buena_Cancel:
	msgbox CeladonCity_DepartmentStore_1F_Buena_Text_Cancel, MSGBOX_DEFAULT
	release
	end

CeladonCity_DepartmentStore_1F_Buena_Option1:
	.string "{STR_VAR_1}$"
CeladonCity_DepartmentStore_1F_Buena_Option2:
	.string "{STR_VAR_2}$"
CeladonCity_DepartmentStore_1F_Buena_Option3:
	.string "{STR_VAR_3}$"

CeladonCity_DepartmentStore_1F_Buena_Text_Listen:
	.string "Welcome to our radio prize desk!\p"
	.string "Listen to BUENA'S PASSWORD on\n"
	.string "your POKéNAV PLUS today.\p"
	.string "Wait until she says the password,\n"
	.string "then come and tell me!\p"
	.string "One correct answer earns a prize,\n"
	.string "once a day!$"
CeladonCity_DepartmentStore_1F_Buena_Text_Question:
	.string "Did you catch today's broadcast?\n"
	.string "What was BUENA's password?$"
CeladonCity_DepartmentStore_1F_Buena_Text_Wrong:
	.string "Sorry, that wasn't today's word.\n"
	.string "Listen again and come back!$"
CeladonCity_DepartmentStore_1F_Buena_Text_Correct:
	.string "That's right! You were listening!\n"
	.string "Here's your prize.$"
CeladonCity_DepartmentStore_1F_Buena_Text_Enjoy:
	.string "Enjoy your prize!\n"
	.string "Tune in again tomorrow!$"
CeladonCity_DepartmentStore_1F_Buena_Text_Claimed:
	.string "You've collected today's prize.\n"
	.string "Come back after tomorrow's show!$"
CeladonCity_DepartmentStore_1F_Buena_Text_Full:
	.string "Your BAG has no room for the prize.\p"
	.string "Make some room and return today.\n"
	.string "I'll keep this prize for you!$"
CeladonCity_DepartmentStore_1F_Buena_Text_Expired:
	.string "The daily password has changed.\n"
	.string "Listen to today's show and return!$"
CeladonCity_DepartmentStore_1F_Buena_Text_Cancel:
	.string "No hurry! Listen to the show,\n"
	.string "then tell me when you're ready.$"
