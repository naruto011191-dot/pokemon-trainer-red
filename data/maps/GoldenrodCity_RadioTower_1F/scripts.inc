GoldenrodCity_RadioTower_1F_MapScripts::
	.byte 0

RadioTower1F_EventScript_Youngster::
	lock
	faceplayer
	msgbox RadioTower1F_Text_Youngster, MSGBOX_DEFAULT
	closemessage
	release
	end

RadioTower1F_EventScript_Lass::
	lock
	faceplayer
	msgbox RadioTower1F_Text_Lass, MSGBOX_DEFAULT
	closemessage
	release
	end

RadioTower1F_EventScript_Whitney::
	lock
	faceplayer
	msgbox RadioTower1F_Text_Whitney1, MSGBOX_DEFAULT
	closemessage
	turnobject LOCALID_GOLDENROD_RADIOTOWER_WHITNEY, DIR_SOUTH
	release
	end

RadioTower1F_EventScript_Reception::
	lock
	faceplayer
	msgbox RadioTower1F_Text_ReceptionistWelcome, MSGBOX_DEFAULT
	goto_if_unset FLAG_GOLDENROD_RADIO_QUIZ_WON, RadioTower1F_EventScript_ReceptionOfferQuiz
	msgbox RadioTower1F_Text_QuizThanks, MSGBOX_DEFAULT
	closemessage
	release
	end

RadioTower1F_EventScript_ReceptionOfferQuiz::
	msgbox RadioTower1F_Text_RadioCardWomanOfferQuiz, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, TRUE, RadioTower1F_EventScript_ReceptionQuiz1
	msgbox RadioTower1F_Text_DeclineQuiz, MSGBOX_DEFAULT
	closemessage
	release
	end

RadioTower1F_EventScript_ReceptionQuiz1::
	msgbox RadioTower1F_Text_QuizQuestion1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, TRUE, RadioTower1F_EventScript_ReceptionQuiz2
	msgbox RadioTower1F_Text_WrongAnswer, MSGBOX_DEFAULT
	closemessage
	release
	end

RadioTower1F_EventScript_ReceptionQuiz2::
	msgbox RadioTower1F_Text_QuizQuestion2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, TRUE, RadioTower1F_EventScript_ReceptionQuiz3
	msgbox RadioTower1F_Text_WrongAnswer, MSGBOX_DEFAULT
	closemessage
	release
	end

RadioTower1F_EventScript_ReceptionQuiz3::
	msgbox RadioTower1F_Text_QuizQuestion3, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, RadioTower1F_EventScript_ReceptionQuiz4
	msgbox RadioTower1F_Text_WrongAnswer, MSGBOX_DEFAULT
	closemessage
	release
	end

RadioTower1F_EventScript_ReceptionQuiz4::
	msgbox RadioTower1F_Text_QuizQuestion4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, TRUE, RadioTower1F_EventScript_ReceptionQuiz5
	msgbox RadioTower1F_Text_WrongAnswer, MSGBOX_DEFAULT
	closemessage
	release
	end

RadioTower1F_EventScript_ReceptionQuiz5::
	msgbox RadioTower1F_Text_QuizQuestion5, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, FALSE, RadioTower1F_EventScript_ReceptionQuizWon
	msgbox RadioTower1F_Text_WrongAnswer, MSGBOX_DEFAULT
	closemessage
	release
	end

RadioTower1F_EventScript_ReceptionQuizWon::
	msgbox RadioTower1F_Text_QuizWin, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_GOLDENROD_RADIOTOWER_WHITNEY, Common_Movement_ExclamationMark
	waitmovement LOCALID_GOLDENROD_RADIOTOWER_WHITNEY
	msgbox RadioTower1F_Text_Whitney2, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOLDENROD_RADIO_QUIZ_WON
	removeobject LOCALID_GOLDENROD_RADIOTOWER_WHITNEY
	release
	end


RadioTower1F_EventScript_JessieJames::
	lockall
	special HasEnoughMonsForDoubleBattle
	goto_if_ne VAR_RESULT, PLAYER_HAS_TWO_USABLE_MONS, RadioTower1F_EventScript_NeedTwoMons
	msgbox RadioTower1F_Text_JessieJamesMotto, MSGBOX_DEFAULT
	trainerbattle_two_trainers TRAINER_GOLDENROD_RADIO_JESSIE, RadioTower1F_Text_JessieDefeat, TRAINER_GOLDENROD_RADIO_JAMES, RadioTower1F_Text_JamesDefeat
	msgbox RadioTower1F_Text_JessieJamesBlastOff, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_GOLDENROD_RADIO_DUO
	removeobject LOCALID_RADIO_TOWER_JESSIE
	removeobject LOCALID_RADIO_TOWER_JAMES
	releaseall
	end

RadioTower1F_EventScript_NeedTwoMons::
	msgbox RadioTower1F_Text_NeedTwoMons, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

RadioTower1F_Text_NeedTwoMons:
	.string "Bring two POKéMON that can fight\n"
	.string "and we'll battle you together.$"

GoldenrodCity_RadioTower_1F_EventScript_LotteryClerk::
	lock
	faceplayer
	goto_if_ne VAR_GOLDENROD_LOTTERY_PRIZE, ITEM_NONE, RadioTower1F_LotteryGivePrize
	specialvar VAR_0x8009, GoldenrodLottery_PrepareTicket
	goto_if_eq VAR_GOLDENROD_LOTTERY_DAY, VAR_0x8009, RadioTower1F_LotteryAlreadyDrawn
	msgbox RadioTower1F_Text_LotteryOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RadioTower1F_LotteryEnd
	specialvar VAR_0x8009, GoldenrodLottery_PrepareTicket
	goto_if_eq VAR_GOLDENROD_LOTTERY_DAY, VAR_0x8009, RadioTower1F_LotteryAlreadyDrawn
	copyvar VAR_GOLDENROD_LOTTERY_DAY, VAR_0x8009
	copyvar VAR_RESULT, VAR_0x8008
	special BufferLottoTicketNumber
	msgbox RadioTower1F_Text_LotteryNumber, MSGBOX_DEFAULT
	copyvar VAR_RESULT, VAR_0x8008
	special PickLotteryCornerTicket
	goto_if_eq VAR_0x8004, 0, RadioTower1F_LotteryNoMatch
	copyvar VAR_GOLDENROD_LOTTERY_PRIZE, VAR_0x8005
	goto_if_eq VAR_0x8006, 0, RadioTower1F_LotteryPartyMatch
	msgbox RadioTower1F_Text_LotteryBoxMatch, MSGBOX_DEFAULT
	goto RadioTower1F_LotteryGivePrize

RadioTower1F_LotteryPartyMatch::
	msgbox RadioTower1F_Text_LotteryPartyMatch, MSGBOX_DEFAULT

RadioTower1F_LotteryGivePrize::
	giveitem VAR_GOLDENROD_LOTTERY_PRIZE
	goto_if_eq VAR_RESULT, FALSE, RadioTower1F_LotteryBagFull
	setvar VAR_GOLDENROD_LOTTERY_PRIZE, ITEM_NONE
	incrementgamestat GAME_STAT_WON_POKEMON_LOTTERY
	goto RadioTower1F_LotteryEnd

RadioTower1F_LotteryBagFull::
	msgbox RadioTower1F_Text_LotteryBagFull, MSGBOX_DEFAULT
	goto RadioTower1F_LotteryEnd

RadioTower1F_LotteryAlreadyDrawn::
	msgbox RadioTower1F_Text_LotteryAlreadyDrawn, MSGBOX_DEFAULT
	goto RadioTower1F_LotteryEnd

RadioTower1F_LotteryNoMatch::
	msgbox RadioTower1F_Text_LotteryNoMatch, MSGBOX_DEFAULT

RadioTower1F_LotteryEnd::
	closemessage
	release
	end

RadioTower1F_Text_LotteryOffer:
	.string "Welcome to the POKéMON LOTTERY!\p"
	.string "I'll check today's ticket against\n"
	.string "the IDs of your POKéMON.\p"
	.string "Would you like to try?$"

RadioTower1F_Text_LotteryNumber:
	.string "Today's ticket number is {STR_VAR_1}!$"

RadioTower1F_Text_LotteryPartyMatch:
	.string "{STR_VAR_1} in your party\n"
	.string "has a matching ID!$"

RadioTower1F_Text_LotteryBoxMatch:
	.string "{STR_VAR_1} in your PC\n"
	.string "has a matching ID!$"

RadioTower1F_Text_LotteryNoMatch:
	.string "Sorry, there was no match today.$"

RadioTower1F_Text_LotteryAlreadyDrawn:
	.string "You've checked today's ticket.\n"
	.string "Please come back tomorrow!$"

RadioTower1F_Text_LotteryBagFull:
	.string "I'll hold your prize until you\n"
	.string "have room in your BAG.$"

RadioTower1F_Text_ReceptionistWelcome:
    .string "Welcome!$"

RadioTower1F_Text_RadioCardWomanOfferQuiz:
    .string "We have a special QUIZ campaign on\n"
    .string "right now.\p"
    .string "Answer five questions correctly to\n"
    .string "win our listeners' applause!\p"
    .string "Would you like to take the QUIZ?$"

RadioTower1F_Text_QuizQuestion1:
    .string "Question 1:\p"
    .string "Is there a POKéMON that appears only\n"
    .string "in the daytime?$"

RadioTower1F_Text_QuizQuestion2:
	.string "Correct!\p"
	.string "Does a POKéNAV PLUS have a radio?$"

RadioTower1F_Text_QuizQuestion3:
	.string "Correct!\p"
	.string "Does KURT use ORAN BERRIES\n"
	.string "to make POKé BALLS?$"

RadioTower1F_Text_QuizQuestion4:
    .string "So far so good!\n"
    .string "Question 4:\p"
    .string "Is FALKNER the VIOLET GYM LEADER\n"
    .string "who uses bird POKéMON?$"

RadioTower1F_Text_QuizQuestion5:
	.string "One more question!\p"
	.string "Is the MOOMOO FARM on ROUTE 30?$"

RadioTower1F_Text_WrongAnswer:
    .string "Oh, dear.\n"
    .string "Sorry, but you got it wrong.\p"
    .string "Please try again!$"

RadioTower1F_Text_DeclineQuiz:
    .string "Oh. I see. Please see me if you\n"
    .string "change your mind.$"

RadioTower1F_Text_QuizWin:
    .string "Bingo! You got it!\n"
    .string "Congratulations!\p"
    .string "You really know your stuff!\n"
    .string "Take our listeners' applause!$"

RadioTower1F_Text_QuizThanks:
    .string "Thanks for playing along!\p"
    .string "Drop by the RADIO TOWER again\n"
    .string "whenever you're in GOLDENROD.$"

RadioTower1F_Text_Whitney1::
	.string "Hi there!\p"
	.string "I heard about the QUIZ to win our\n"
	.string "listeners' applause, so I came\l"
	.string "here…\p"
	.string "But this QUIZ is so hard!$"

RadioTower1F_Text_Whitney2:
	.string "Thanks for taking the quiz!\p"
	.string "I'm running late.\n"
	.string "Here, take this before I go!$"

RadioTower1F_Text_Lass:
    .string "BEN is a fabulous DJ.\p"
    .string "His sweet voice makes me melt!$"

RadioTower1F_Text_Youngster:
    .string "I love MARY, from POKéMON TALK.\p"
    .string "I only know what she sounds like,\n"
    .string "though.$"

RadioTower1F_Text_JessieJamesMotto:
	.string "Prepare for trouble… and make it\n"
	.string "double!\p"
	.string "It's TEAM ROCKET! Hand over your\n"
	.string "POKéMON, you little twerp!$"

RadioTower1F_Text_JessieDefeat:
	.string "JESSIE: How dare you!$"

RadioTower1F_Text_JamesDefeat:
	.string "JAMES: It's not fair!$"

RadioTower1F_Text_JessieJamesBlastOff:
	.string "JESSIE & JAMES: We're blasting off\n"
	.string "agaaain!$"
