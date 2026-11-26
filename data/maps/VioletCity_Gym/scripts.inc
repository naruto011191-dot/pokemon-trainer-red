VioletCity_Gym_MapScripts::
    .byte 0

VioletCity_Gym_EventScript_Falkner::
    lock
    faceplayer
    goto_if_defeated TRAINER_JOHTO_LEADER_FALKNER, VioletCity_Gym_EventScript_Falkner_Defeated
    msgbox VioletCity_Gym_EventScript_Falkner_Challenge, MSGBOX_DEFAULT
    closemessage
    trainerbattle_no_intro TRAINER_JOHTO_LEADER_FALKNER, VioletCity_Gym_EventScript_Falkner_BattleEnd
    goto_if_defeated TRAINER_JOHTO_LEADER_FALKNER, VioletCity_Gym_EventScript_Falkner_Defeated
    release
    end

VioletCity_Gym_EventScript_Falkner_Defeated::
    goto_if_set FLAG_GOT_JOHTO_FALKNER_RARE_CANDY, VioletCity_Gym_EventScript_Falkner_PostReward
    giveitem ITEM_RARE_CANDY
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_GOT_JOHTO_FALKNER_RARE_CANDY

VioletCity_Gym_EventScript_Falkner_PostReward:
    msgbox VioletCity_Gym_EventScript_Falkner_After, MSGBOX_DEFAULT
    release
    end

VioletCity_Gym_EventScript_Falkner_Challenge:
    .string "I'm FALKNER, the GYM LEADER.\p"
    .string "My team is ready. Let's battle!$"

VioletCity_Gym_EventScript_Falkner_BattleEnd:
    .string "That was a fine battle!$"

VioletCity_Gym_EventScript_Falkner_After:
    .string "Well battled, {PLAYER}!\p"
    .string "My favorite move is DOUBLE TEAM.\n"
    .string "It keeps opponents guessing.$"

VioletCity_Gym_EventScript_Abe::
	trainerbattle_single TRAINER_VIOLET_GYM_ABE, VioletGym_Text_BirdKeeperAbe_Seen, VioletGym_Text_BirdKeeperAbe_Beaten
	msgbox VioletGym_Text_BirdKeeperAbe_After, MSGBOX_AUTOCLOSE
	end

VioletCity_Gym_EventScript_Rod::
	trainerbattle_single TRAINER_VIOLET_GYM_ROD, VioletGym_Text_BirdKeeperRod_Seen, VioletGym_Text_BirdKeeperRod_Beaten
	msgbox VioletGym_Text_BirdKeeperRod_After, MSGBOX_AUTOCLOSE
	end

VioletCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_defeated TRAINER_JOHTO_LEADER_FALKNER, VioletCity_Gym_EventScript_GymGuy2
	msgbox VioletGym_Text_GymGuide_Intro, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_Gym_EventScript_GymGuy2::
	msgbox VioletGym_Text_GymGuide_Win, MSGBOX_DEFAULT
	release
	end

VioletGym_Text_BirdKeeperAbe_Seen:
	.string "Let me see if you are good\n"
	.string "enough to face FALKNER!$"

VioletGym_Text_BirdKeeperAbe_Beaten:
	.string "This can't be true!$"

VioletGym_Text_BirdKeeperAbe_After:
	.string "This is pathetic, losing to some\n"
	.string "rookie trainer…$"

VioletGym_Text_BirdKeeperRod_Seen:
	.string "The keyword is guts!\p"
	.string "Those here are training night and\n"
	.string "day to become bird POKéMON masters.\p"
	.string "Come on!$"

VioletGym_Text_BirdKeeperRod_Beaten:
	.string "Gaaah!$"

VioletGym_Text_BirdKeeperRod_After:
	.string "FALKNER's skills are for real!\p"
	.string "Don't get cocky just because\n"
	.string "you beat me!$"

VioletGym_Text_GymGuide_Intro:
	.string "FALKNER trains Flying-type\n"
	.string "POKéMON. His NOCTOWL is tough\l"
	.string "and carries a BERRY.\p"
	.string "Try ELECTRIC or ROCK moves! The\n"
	.string "students at the ACADEMY can give\l"
	.string "you more advice.$"

VioletGym_Text_GymGuide_Win:
	.string "Nice battle! Keep it up,\n"
	.string "and you'll be the CHAMP in no\l"
	.string "time at all!$"
