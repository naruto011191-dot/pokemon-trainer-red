EcruteakCity_Gym_MapScripts::
    .byte 0

EcruteakCity_Gym_EventScript_Morty::
    lock
    faceplayer
    goto_if_defeated TRAINER_JOHTO_LEADER_MORTY, EcruteakCity_Gym_EventScript_Morty_Defeated
    msgbox EcruteakCity_Gym_EventScript_Morty_Challenge, MSGBOX_DEFAULT
    closemessage
    trainerbattle_no_intro TRAINER_JOHTO_LEADER_MORTY, EcruteakCity_Gym_EventScript_Morty_BattleEnd
    goto_if_defeated TRAINER_JOHTO_LEADER_MORTY, EcruteakCity_Gym_EventScript_Morty_Defeated
    release
    end

EcruteakCity_Gym_EventScript_Morty_Defeated::
    goto_if_set FLAG_GOT_JOHTO_MORTY_RARE_CANDY, EcruteakCity_Gym_EventScript_Morty_PostReward
    giveitem ITEM_RARE_CANDY
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_GOT_JOHTO_MORTY_RARE_CANDY

EcruteakCity_Gym_EventScript_Morty_PostReward:
    msgbox EcruteakCity_Gym_EventScript_Morty_After, MSGBOX_DEFAULT
    release
    end

EcruteakCity_Gym_EventScript_Morty_Challenge:
    .string "I'm MORTY, the GYM LEADER.\p"
    .string "My team is ready. Let's battle!$"

EcruteakCity_Gym_EventScript_Morty_BattleEnd:
    .string "That was a fine battle!$"

EcruteakCity_Gym_EventScript_Morty_After:
    .string "Well battled, {PLAYER}!\p"
    .string "My favorite move is SHADOW BALL.\n"
    .string "Even one shadow can hit hard.$"

EcruteakCity_Gym_EventScript_GymGuy::
	lock
	faceplayer
	goto_if_defeated TRAINER_JOHTO_LEADER_MORTY, EcruteakCity_Gym_EventScript_GymGuy2
	msgbox EcruteakCity_GymGuideText, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Gym_EventScript_GymGuy2::
	msgbox EcruteakCity_GymGuideWinText, MSGBOX_DEFAULT
	release
	end

EcruteakCity_GymGuideText:
	.string "The trainers here use GHOST and\n"
	.string "DARK-type POKéMON.\p"
	.string "They say MORTY once trained with\n"
	.string "a STANTLER whose antlers could\l"
	.string "give you strange nightmares.$"

EcruteakCity_GymGuideWinText:
	.string "Whew, {PLAYER}. You did great!\p"
	.string "I was cowering in the corner\n"
	.string "out of pure terror!$"

EcruteakCity_Gym_EventScript_Gastly::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_GASTLY, CRY_MODE_NORMAL
	msgbox EcruteakCity_Gym_Text_Gastly, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EcruteakCity_Gym_Text_Gastly:
	.string "GASTLY: Ga… Gasuuu…$"

EcruteakCity_Gym_EventScript_Haunter::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_HAUNTER, CRY_MODE_NORMAL
	msgbox EcruteakCity_Gym_Text_Haunter, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EcruteakCity_Gym_Text_Haunter:
	.string "HAUNTER: Hyuuu hyu hyu!$"

EcruteakCity_Gym_EventScript_Jeffrey::
	trainerbattle_single TRAINER_ECRUTEAK_GYM_JEFFREY, SageJeffreySeenText, SageJeffreyBeatenText
	msgbox SageJeffreyAfterBattleText, MSGBOX_AUTOCLOSE
	end

SageJeffreySeenText:
	.string "I spent the spring with my\n"
	.string "POKéMON.\p"
	.string "Then summer, fall, and winter...\p"
	.string "Then spring came again.\n"
	.string "We've been together a long time.$"

SageJeffreyBeatenText:
	.string "Wins and losses--I've known\n"
	.string "them both.$"

SageJeffreyAfterBattleText:
	.string "Where did POKéMON come from?$"

EcruteakCity_Gym_EventScript_Martha::
	trainerbattle_single TRAINER_ECRUTEAK_GYM_MARTHA, MediumMarthaSeenText, MediumMarthaBeatenText
	msgbox MediumMarthaAfterBattleText, MSGBOX_AUTOCLOSE
	end

MediumMarthaSeenText:
	.string "I shall win!$"

MediumMarthaBeatenText:
	.string "I... I... I lost!$"

MediumMarthaAfterBattleText:
	.string "The one who wants to win the\n"
	.string "most is the one who will!$"

EcruteakCity_Gym_EventScript_Ping::
	trainerbattle_single TRAINER_ECRUTEAK_GYM_PING, SagePingSeenText, SagePingBeatenText
	msgbox SagePingAfterBattleText, MSGBOX_AUTOCLOSE
	end

SagePingSeenText:
	.string "Can you inflict any damage\n"
	.string "on our POKéMON?$"

SagePingBeatenText:
	.string "Ah! Well done!$"

SagePingAfterBattleText:
	.string "We use GHOST-type POKéMON.\p"
	.string "No NORMAL-type attacks can\n"
	.string "harm them!$"

EcruteakCity_Gym_EventScript_Grace::
	trainerbattle_single TRAINER_ECRUTEAK_GYM_GRACE, MediumGraceSeenText, MediumGraceBeatenText
	msgbox MediumGraceAfterBattleText, MSGBOX_AUTOCLOSE
	end

MediumGraceSeenText:
	.string "Stumped by our dark corridors?\n"
	.string "Defeat me if you want a hint!$"

MediumGraceBeatenText:
	.string "Wha-what?$"

MediumGraceAfterBattleText:
	.string "Fine. I'll tell you the secret\n"
	.string "of the shadows.\p"
	.string "The path is right in front of\n"
	.string "your eyes!$"
