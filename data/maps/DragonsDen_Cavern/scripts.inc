DragonsDen_Cavern_MapScripts::
    .byte 0

DragonsDen_Cavern_EventScript_Darin::
	trainerbattle_single TRAINER_DRAGONS_DEN_DARIN, DragonsDen_Cavern_Text_CooltrainermDarinSeen, DragonsDen_Cavern_Text_CooltrainermDarinBeaten
	msgbox DragonsDen_Cavern_Text_CooltrainermDarinAfter, MSGBOX_AUTOCLOSE
	end

DragonsDen_Cavern_EventScript_Cara::
	trainerbattle_single TRAINER_DRAGONS_DEN_CARA, DragonsDen_Cavern_Text_CooltrainerfCaraSeen, DragonsDen_Cavern_Text_CooltrainerfCaraBeaten
	msgbox DragonsDen_Cavern_Text_CooltrainerfCaraAfter, MSGBOX_AUTOCLOSE
	end

DragonsDen_Cavern_EventScript_TwinLea::
	trainerbattle_double TRAINER_DRAGONS_DEN_LEA_AND_PIA, DragonsDen_Cavern_Text_TwinsLeaandPia1Seen, DragonsDen_Cavern_Text_TwinsLeaandPia1Beaten, DragonsDen_Cavern_Text_NeedTwoPokemon
	msgbox DragonsDen_Cavern_Text_TwinsLeaandPia1After, MSGBOX_DEFAULT
	release
	end

DragonsDen_Cavern_EventScript_TwinPia::
	trainerbattle_double TRAINER_DRAGONS_DEN_LEA_AND_PIA, DragonsDen_Cavern_Text_TwinsLeaandPia2Seen, DragonsDen_Cavern_Text_TwinsLeaandPia2Beaten, DragonsDen_Cavern_Text_NeedTwoPokemon
	msgbox DragonsDen_Cavern_Text_TwinsLeaandPia2After, MSGBOX_DEFAULT
	release
	end

DragonsDen_Cavern_EventScript_Item_Dragon_Fang::
	finditem ITEM_DRAGON_FANG
	end
DragonsDen_Cavern_EventScript_Item_Max_Potion::
	finditem ITEM_MAX_POTION
	end

DragonsDen_Cavern_EventScript_Item_PP_Max::
	finditem ITEM_PP_MAX
	end

DragonsDen_Cavern_Text_CooltrainermDarinSeen:
    .string "You! How dare you enter\n"
    .string "uninvited!$"

DragonsDen_Cavern_Text_CooltrainermDarinBeaten:
    .string "S-strong!$"

DragonsDen_Cavern_Text_CooltrainermDarinAfter:
    .string "The SHRINE ahead is home to the\n"
    .string "MASTER of our dragon-user clan.\p"
    .string "You're not allowed to just go in!$"

DragonsDen_Cavern_Text_CooltrainerfCaraSeen:
    .string "You shouldn't be in here!$"

DragonsDen_Cavern_Text_CooltrainerfCaraBeaten:
    .string "Oh yikes, I lost!$"

DragonsDen_Cavern_Text_CooltrainerfCaraAfter:
    .string "Soon I'm going to get permission\n"
    .string "from our MASTER to use dragons.\p"
    .string "When I do, I'm going to become an\n"
    .string "admirable dragon trainer and gain\l"
    .string "our MASTER's approval.$"

DragonsDen_Cavern_Text_TwinsLeaandPia1Seen:
    .string "It's a stranger we don't know.$"

DragonsDen_Cavern_Text_TwinsLeaandPia1Beaten:
    .string "Ouchies.$"

DragonsDen_Cavern_Text_TwinsLeaandPia1After:
    .string "It was like having to battle\n"
    .string "LANCE.$"

DragonsDen_Cavern_Text_TwinsLeaandPia2Seen:
    .string "Who are you?$"

DragonsDen_Cavern_Text_TwinsLeaandPia2Beaten:
    .string "Meanie.$"

DragonsDen_Cavern_Text_TwinsLeaandPia2After:
    .string "We'll tell on you.\p"
    .string "MASTER will be angry with you.$"

DragonsDen_Cavern_Text_NeedTwoPokemon:
	.string "Bring two POKéMON that can battle.$"

DragonsDen_Cavern_EventScript_Whirlpool::
	lockall
	goto_if_not_defeated TRAINER_JOHTO_LEADER_PRYCE, DragonsDen_Cavern_WhirlpoolBlocked
	playse SE_M_WHIRLPOOL
	goto_if_eq VAR_FACING, DIR_NORTH, DragonsDen_Cavern_WhirlpoolNorth
	goto_if_eq VAR_FACING, DIR_SOUTH, DragonsDen_Cavern_WhirlpoolSouth
	goto_if_eq VAR_FACING, DIR_EAST, DragonsDen_Cavern_WhirlpoolEast
	goto_if_eq VAR_FACING, DIR_WEST, DragonsDen_Cavern_WhirlpoolWest
	releaseall
	end

DragonsDen_Cavern_WhirlpoolBlocked:
	msgbox DragonsDen_Cavern_Text_WhirlpoolBlocked, MSGBOX_DEFAULT
	releaseall
	end

DragonsDen_Cavern_Text_WhirlpoolBlocked:
	.string "The current is too strong. You need\n"
	.string "the GLACIER BADGE to cross.$"

DragonsDen_Cavern_WhirlpoolNorth:
	applymovement OBJ_EVENT_ID_PLAYER, DragonsDen_Cavern_Movement_WhirlpoolNorth
	waitmovement 0
	releaseall
	end

DragonsDen_Cavern_Movement_WhirlpoolNorth:
	slide_up
	slide_up
	slide_up
	step_end

DragonsDen_Cavern_WhirlpoolSouth:
	applymovement OBJ_EVENT_ID_PLAYER, DragonsDen_Cavern_Movement_WhirlpoolSouth
	waitmovement 0
	releaseall
	end

DragonsDen_Cavern_Movement_WhirlpoolSouth:
	slide_down
	slide_down
	slide_down
	step_end

DragonsDen_Cavern_WhirlpoolEast:
	applymovement OBJ_EVENT_ID_PLAYER, DragonsDen_Cavern_Movement_WhirlpoolEast
	waitmovement 0
	releaseall
	end

DragonsDen_Cavern_Movement_WhirlpoolEast:
	slide_right
	slide_right
	slide_right
	step_end

DragonsDen_Cavern_WhirlpoolWest:
	applymovement OBJ_EVENT_ID_PLAYER, DragonsDen_Cavern_Movement_WhirlpoolWest
	waitmovement 0
	releaseall
	end

DragonsDen_Cavern_Movement_WhirlpoolWest:
	slide_left
	slide_left
	slide_left
	step_end
