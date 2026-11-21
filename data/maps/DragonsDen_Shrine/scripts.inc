DragonsDen_Shrine_MapScripts::
    .byte 0

DragonsDen_Shrine_EventScript_Elder::
	lock
	faceplayer
	goto_if_set FLAG_DRAGONS_DEN_DRATINI_RECEIVED, DragonsDen_Shrine_EventScript_ElderAlreadyGotDratini
	goto_if_set FLAG_DRAGONS_DEN_QUIZ_PASSED, DragonsDen_Shrine_EventScript_ElderChooseDratini
	goto DragonsDen_Shrine_EventScript_ElderOfferQuiz

DragonsDen_Shrine_EventScript_ElderOfferQuiz::
	msgbox DragonsDen_Shrine_Text_ElderGreeting, MSGBOX_DEFAULT
	setvar VAR_0x8004, 0
	goto DragonsDen_Shrine_EventScript_ElderQuiz1

DragonsDen_Shrine_EventScript_ElderQuiz1::
	message DragonsDen_Shrine_Text_Question1
	multichoice 20, 6, MULTI_DRAGONS_DEN_QUIZ_1, FALSE
	switch VAR_RESULT
	case 0, DragonsDen_Shrine_EventScript_ElderQuiz1Correct
	case 2, DragonsDen_Shrine_EventScript_ElderQuiz1Correct
	case MULTI_B_PRESSED, DragonsDen_Shrine_EventScript_ElderQuiz1
	call DragonsDen_Shrine_EventScript_ElderWrong
	goto DragonsDen_Shrine_EventScript_ElderQuiz1

DragonsDen_Shrine_EventScript_ElderQuiz1Correct::
	msgbox DragonsDen_Shrine_Text_RightAnswer, MSGBOX_DEFAULT
	goto DragonsDen_Shrine_EventScript_ElderQuiz2

DragonsDen_Shrine_EventScript_ElderQuiz2::
	message DragonsDen_Shrine_Text_Question2
	multichoice 20, 6, MULTI_DRAGONS_DEN_QUIZ_2, FALSE
	switch VAR_RESULT
	case 0, DragonsDen_Shrine_EventScript_ElderQuiz2Correct
	case 1, DragonsDen_Shrine_EventScript_ElderQuiz2Correct
	case MULTI_B_PRESSED, DragonsDen_Shrine_EventScript_ElderQuiz2
	call DragonsDen_Shrine_EventScript_ElderWrong
	goto DragonsDen_Shrine_EventScript_ElderQuiz2

DragonsDen_Shrine_EventScript_ElderQuiz2Correct::
	msgbox DragonsDen_Shrine_Text_RightAnswer, MSGBOX_DEFAULT
	goto DragonsDen_Shrine_EventScript_ElderQuiz3

DragonsDen_Shrine_EventScript_ElderQuiz3::
	message DragonsDen_Shrine_Text_Question3
	multichoice 20, 6, MULTI_DRAGONS_DEN_QUIZ_3, FALSE
	switch VAR_RESULT
	case 1, DragonsDen_Shrine_EventScript_ElderQuiz3Correct
	case 2, DragonsDen_Shrine_EventScript_ElderQuiz3Correct
	case MULTI_B_PRESSED, DragonsDen_Shrine_EventScript_ElderQuiz3
	call DragonsDen_Shrine_EventScript_ElderWrong
	goto DragonsDen_Shrine_EventScript_ElderQuiz3

DragonsDen_Shrine_EventScript_ElderQuiz3Correct::
	msgbox DragonsDen_Shrine_Text_RightAnswer, MSGBOX_DEFAULT
	goto DragonsDen_Shrine_EventScript_ElderQuiz4

DragonsDen_Shrine_EventScript_ElderQuiz4::
	message DragonsDen_Shrine_Text_Question4
	multichoice 20, 6, MULTI_DRAGONS_DEN_QUIZ_4, FALSE
	switch VAR_RESULT
	case 0, DragonsDen_Shrine_EventScript_ElderQuiz4Correct
	case 2, DragonsDen_Shrine_EventScript_ElderQuiz4Correct
	case MULTI_B_PRESSED, DragonsDen_Shrine_EventScript_ElderQuiz4
	call DragonsDen_Shrine_EventScript_ElderWrong
	goto DragonsDen_Shrine_EventScript_ElderQuiz4

DragonsDen_Shrine_EventScript_ElderQuiz4Correct::
	msgbox DragonsDen_Shrine_Text_RightAnswer, MSGBOX_DEFAULT
	goto DragonsDen_Shrine_EventScript_ElderQuiz5

DragonsDen_Shrine_EventScript_ElderQuiz5::
	message DragonsDen_Shrine_Text_Question5
	multichoice 20, 6, MULTI_DRAGONS_DEN_QUIZ_5, FALSE
	switch VAR_RESULT
	case 2, DragonsDen_Shrine_EventScript_ElderQuizFinish
	case MULTI_B_PRESSED, DragonsDen_Shrine_EventScript_ElderQuiz5
	call DragonsDen_Shrine_EventScript_ElderWrong
	goto DragonsDen_Shrine_EventScript_ElderQuiz5

DragonsDen_Shrine_EventScript_ElderWrong::
	msgbox DragonsDen_Shrine_Text_WrongAnswer1, MSGBOX_DEFAULT
	setvar VAR_0x8004, 1
	return

DragonsDen_Shrine_EventScript_ElderQuizFinish::
	msgbox DragonsDen_Shrine_Text_RightAnswer, MSGBOX_DEFAULT
	delay 20
	msgbox DragonsDen_Shrine_Text_PassedTest, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_DRAGONS_DEN_QUIZ_PASSED
	call_if_eq VAR_0x8004, 0, DragonsDen_Shrine_EventScript_SavePerfectQuiz
	goto DragonsDen_Shrine_EventScript_ElderChooseDratini

DragonsDen_Shrine_EventScript_SavePerfectQuiz:
	setflag FLAG_DRAGONS_DEN_QUIZ_PERFECT
	return


DragonsDen_Shrine_Text_ElderGreeting:
    .string "Welcome to the DRAGON SHRINE.\p"
    .string "I have five questions for you.\n"
    .string "Ready?$"

DragonsDen_Shrine_Text_Question1:
    .string "What are POKéMON to you?$"

DragonsDen_Shrine_Text_Question2:
    .string "What helps you to win battles?$"

DragonsDen_Shrine_Text_Question3:
    .string "What kind of trainer do you wish\n"
    .string "to battle?$"

DragonsDen_Shrine_Text_Question4:
    .string "What is most important for\n"
    .string "raising POKéMON?$"

DragonsDen_Shrine_Text_Question5:
    .string "Strong POKéMON. Weak POKéMON.\n"
    .string "Which is more important?$"

DragonsDen_Shrine_Text_WrongAnswer1:
    .string "Hah? I didn't quite catch that…$"

DragonsDen_Shrine_Text_RightAnswer:
    .string "Oh, I understand…$"

DragonsDen_Shrine_Text_PassedTest:
    .string "Hm… I see…\p"
    .string "You care deeply for POKéMON.\p"
    .string "Very commendable.\p"
    .string "That conviction is what is\n"
    .string "important!\p"
    .string "{PLAYER}, don't lose that belief.\p"
    .string "It will see you through at the\n"
    .string "POKéMON LEAGUE.$"

DragonsDen_Shrine_EventScript_Elder2::
	msgbox DragonsDen_Shrine_Text_Elder2, MSGBOX_NPC
	end

DragonsDen_Shrine_EventScript_Elder3::
	msgbox DragonsDen_Shrine_Text_Elder3, MSGBOX_NPC
	end

DragonsDen_Shrine_Text_Elder2:
    .string "It's been quite some time since a\n"
    .string "trainer has gained our MASTER's\l"
    .string "rare approval.\p"
    .string "In fact, not since Master LANCE.$"

DragonsDen_Shrine_Text_Elder3:
    .string "You know young Master LANCE?\p"
    .string "He looks so much like our MASTER\n"
    .string "did in his youth.\p"
    .string "It's in their blood.$"

DragonsDen_Shrine_EventScript_ElderChooseDratini:
	msgbox DragonsDen_Shrine_Text_TakeThisDratini, MSGBOX_DEFAULT
	goto_if_set FLAG_DRAGONS_DEN_QUIZ_PERFECT, DragonsDen_Shrine_EventScript_ElderGiveSpecialDratini
	givemon SPECIES_DRATINI, 15
	goto DragonsDen_Shrine_EventScript_ElderFinishGift

DragonsDen_Shrine_EventScript_ElderGiveSpecialDratini:
	givemon SPECIES_DRATINI, 15, move1=MOVE_EXTREME_SPEED

DragonsDen_Shrine_EventScript_ElderFinishGift:
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	setflag FLAG_DRAGONS_DEN_DRATINI_RECEIVED
	msgbox DragonsDen_Shrine_Text_SymbolicDragon, MSGBOX_DEFAULT
	release
	end

DragonsDen_Shrine_EventScript_ElderAlreadyGotDratini:
	msgbox DragonsDen_Shrine_Text_ComeAgain, MSGBOX_DEFAULT
	release
	end

DragonsDen_Shrine_Text_TakeThisDratini:
    .string "Hm… Good to see you here.\p"
    .string "Your arrival is most fortunate.\p"
    .string "I have something for you.\p"
    .string "Take this DRATINI as proof that I\n"
    .string "have recognized your worth.$"

DragonsDen_Shrine_Text_SymbolicDragon:
    .string "Dragon POKéMON are symbolic of our\n"
    .string "clan.\p"
    .string "You have shown that you can be\n"
    .string "entrusted with one.$"

DragonsDen_Shrine_Text_ComeAgain:
    .string "Come again, if you so desire.$"
