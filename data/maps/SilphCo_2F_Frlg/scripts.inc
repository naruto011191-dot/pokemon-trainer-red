SilphCo_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_2F_OnLoad
	.byte 0

SilphCo_2F_OnLoad::
	call_if_unset FLAG_SILPH_2F_DOOR_1, EventScript_Close2FDoor1
	call_if_unset FLAG_SILPH_2F_DOOR_2, EventScript_Close2FDoor2
	end

SilphCo_2F_EventScript_ThunderWaveTutor::
        lock
        faceplayer
        goto_if_set FLAG_TUTOR_THUNDER_WAVE, SilphCo_2F_EventScript_AssaultVestAlreadyGiven
        msgbox SilphCo_2F_Text_AssaultVestIntro, MSGBOX_DEFAULT
        checkitemspace ITEM_ASSAULT_VEST
        goto_if_eq VAR_RESULT, FALSE, SilphCo_2F_EventScript_AssaultVestNoRoom
        giveitem_msg SilphCo_2F_Text_ReceivedAssaultVest, ITEM_ASSAULT_VEST
        setflag FLAG_TUTOR_THUNDER_WAVE
        msgbox SilphCo_2F_Text_AssaultVestExplanation, MSGBOX_DEFAULT
        release
        end

SilphCo_2F_EventScript_AssaultVestAlreadyGiven::
        msgbox SilphCo_2F_Text_AssaultVestAlreadyGiven, MSGBOX_DEFAULT
        release
        end

SilphCo_2F_EventScript_AssaultVestNoRoom::
        msgbox SilphCo_2F_Text_AssaultVestNoRoom, MSGBOX_DEFAULT
        release
        end

SilphCo_2F_Text_AssaultVestIntro::
        .string "You look ready for a serious\n"
        .string "battle.\p"
        .string "Take this. It's made for POKéMON\n"
        .string "that prefer attacking.$"

SilphCo_2F_Text_ReceivedAssaultVest::
        .string "{PLAYER} received the ASSAULT VEST!$"

SilphCo_2F_Text_AssaultVestExplanation::
        .string "The ASSAULT VEST boosts SP. DEF,\n"
        .string "but prevents the use of status moves.$"

SilphCo_2F_Text_AssaultVestAlreadyGiven::
        .string "That ASSAULT VEST is best suited\n"
        .string "to an aggressive battler.$"

SilphCo_2F_Text_AssaultVestNoRoom::
        .string "Your BAG is full.\n"
        .string "Come back after making room.$"

SilphCo_2F_EventScript_FloorSign::
	msgbox SilphCo_2F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_2F_EventScript_Connor::
	trainerbattle_single TRAINER_SCIENTIST_CONNOR, SilphCo_2F_Text_ConnorIntro, SilphCo_2F_Text_ConnorDefeat
	msgbox SilphCo_2F_Text_ConnorPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Jerry::
	trainerbattle_single TRAINER_SCIENTIST_JERRY, SilphCo_2F_Text_JerryIntro, SilphCo_2F_Text_JerryDefeat
	msgbox SilphCo_2F_Text_JerryPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Grunt1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_23, SilphCo_2F_Text_Grunt1Intro, SilphCo_2F_Text_Grunt1Defeat
	msgbox SilphCo_2F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_EventScript_Grunt2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_24, SilphCo_2F_Text_Grunt2Intro, SilphCo_2F_Text_Grunt2Defeat
	msgbox SilphCo_2F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_2F_Text_ConnorIntro::
	.string "Help!\n"
	.string "I'm a SILPH employee.$"

SilphCo_2F_Text_ConnorDefeat::
	.string "How did you know\n"
	.string "I was a ROCKET?$"

SilphCo_2F_Text_ConnorPostBattle::
	.string "I work for both SILPH and TEAM\n"
	.string "ROCKET.$"

SilphCo_2F_Text_JerryIntro::
	.string "It's off-limits here!\n"
	.string "Go home!$"

SilphCo_2F_Text_JerryDefeat::
	.string "You're good.$"

SilphCo_2F_Text_JerryPostBattle::
	.string "Can you solve the maze in here?\n"
	.string "It's not easy, I tell you!$"

SilphCo_2F_Text_Grunt1Intro::
	.string "No kids are allowed in here!$"

SilphCo_2F_Text_Grunt1Defeat::
	.string "Tough!$"

SilphCo_2F_Text_Grunt1PostBattle::
	.string "Diamond-shaped tiles are teleport\n"
	.string "blocks.\p"
	.string "They're transporters for this\n"
	.string "high-tech building.$"

SilphCo_2F_Text_Grunt2Intro::
	.string "Hey, kid!\n"
	.string "What are you wandering here for?$"

SilphCo_2F_Text_Grunt2Defeat::
	.string "I goofed!$"

SilphCo_2F_Text_Grunt2PostBattle::
	.string "SILPH CO. will be associated with\n"
	.string "TEAM ROCKET!$"

Text_ThunderWaveTeach::
	.string "Eeek!\n"
	.string "No! Stop! Help!\p"
	.string "Oh, you're not with TEAM ROCKET.\n"
	.string "I'm sorry, I thought…\p"
	.string "Will you forgive me if I teach\n"
	.string "you the THUNDER WAVE technique?$"

Text_ThunderWaveDeclined::
	.string "Oh…\n"
	.string "But THUNDER WAVE is convenient…$"

Text_ThunderWaveWhichMon::
	.string "Which POKéMON should I teach\n"
	.string "THUNDER WAVE?$"

Text_ThunderWaveTaught::
	.string "THUNDER WAVE causes paralysis in\n"
	.string "the target POKéMON.\p"
	.string "A paralyzed POKéMON may be unable\n"
	.string "to move in battle.\p"
	.string "It's an ELECTRIC-type move, so it\n"
	.string "won't work on some POKéMON.$"

SilphCo_2F_Text_FloorSign::
	.string "SILPH CO. HEAD OFFICE\n"
	.string "2F$"

