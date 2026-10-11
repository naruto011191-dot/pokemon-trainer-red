MtEmber_Exterior_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtEmber_Exterior_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MtEmber_Exterior_OnLoad
	.byte 0

MtEmber_Exterior_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_MT_EMBER_EXTERIOR
	call_if_eq VAR_MAP_SCENE_MT_EMBER_EXTERIOR, 2, MtEmber_Exterior_EventScript_RocketsFaceDown
        call MtEmber_Exterior_EventScript_UpdateGroudon
        call_if_unset FLAG_FOUGHT_MT_EMBER_HEATRAN, MtEmber_Exterior_EventScript_HideVolcanion
	end

MtEmber_Exterior_EventScript_HideVolcanion::
        removeobject LOCALID_VOLCANION
        return

MtEmber_Exterior_EventScript_UpdateGroudon::
        setflag FLAG_HIDE_MT_EMBER_GROUDON
        goto_if_unset FLAG_UNLOCKED_WEATHER_TRIO, MtEmber_Exterior_EventScript_UpdateGroudonReturn
        goto_if_set FLAG_FOUGHT_MT_EMBER_GROUDON, MtEmber_Exterior_EventScript_UpdateGroudonReturn
        clearflag FLAG_HIDE_MT_EMBER_GROUDON

MtEmber_Exterior_EventScript_UpdateGroudonReturn::
        return

MtEmber_Exterior_EventScript_RocketsFaceDown::
	setobjectmovementtype LOCALID_MT_EMBER_GRUNT1, MOVEMENT_TYPE_FACE_DOWN
	setobjectmovementtype LOCALID_MT_EMBER_GRUNT2, MOVEMENT_TYPE_FACE_DOWN
	return

MtEmber_Exterior_OnLoad::
	call_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 4, MtEmber_Exterior_EventScript_OpenCave
	end

MtEmber_Exterior_EventScript_OpenCave::
	setmetatile 42, 39, METATILE_MtEmber_CaveEntrance, 0
	return

MtEmber_Exterior_EventScript_Grunt1::
	lock
	goto_if_defeated TRAINER_TEAM_ROCKET_GRUNT_43, MtEmber_Exterior_EventScript_Grunt1Defeated
	goto_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 4, MtEmber_Exterior_EventScript_BattleGrunt1
	msgbox MtEmber_Exterior_Text_WellTryDiggingHere
	release
	end

MtEmber_Exterior_EventScript_Grunt1Defeated::
	msgbox MtEmber_Exterior_Text_Grunt1PostBattle
	release
	end

MtEmber_Exterior_EventScript_BattleGrunt1::
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_FacePlayer
	waitmovement 0
	playbgm MUS_RG_ENCOUNTER_ROCKET, 0
	msgbox MtEmber_Exterior_Text_Grunt1Intro
	trainerbattle_no_intro TRAINER_TEAM_ROCKET_GRUNT_43, MtEmber_Exterior_Text_Grunt1Defeat
	msgbox MtEmber_Exterior_Text_Grunt1PostBattle
	goto_if_defeated TRAINER_TEAM_ROCKET_GRUNT_44, MtEmber_Exterior_EventScript_DefeatedBothGrunts
	release
	end

MtEmber_Exterior_EventScript_DefeatedBothGrunts::
	msgbox MtEmber_Exterior_Text_WellRegroupDontStepInsideThere
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_MT_EMBER_GRUNT1
	removeobject LOCALID_MT_EMBER_GRUNT2
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

MtEmber_Exterior_EventScript_Grunt2::
	lock
	faceplayer
	goto_if_defeated TRAINER_TEAM_ROCKET_GRUNT_44, MtEmber_Exterior_EventScript_DefeatedGrunt2
	goto_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 4, MtEmber_Exterior_EventScript_BattleGrunt2
	msgbox MtEmber_Exterior_Text_YoureInTheWayGetLost
	closemessage
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MtEmber_Exterior_EventScript_DefeatedGrunt2::
	msgbox MtEmber_Exterior_Text_Grunt2PostBattle
	release
	end

MtEmber_Exterior_EventScript_BattleGrunt2::
	playbgm MUS_RG_ENCOUNTER_ROCKET, 0
	msgbox MtEmber_Exterior_Text_Grunt2Intro
	trainerbattle_no_intro TRAINER_TEAM_ROCKET_GRUNT_44, MtEmber_Exterior_Text_Grunt2Defeat
	msgbox MtEmber_Exterior_Text_Grunt2PostBattle
	goto_if_defeated TRAINER_TEAM_ROCKET_GRUNT_43, MtEmber_Exterior_EventScript_DefeatedBothGrunts
	release
	end

MtEmber_Exterior_EventScript_RocketPasswordScene::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	msgbox MtEmber_Exterior_Text_PunchedThroughAtLast
	message MtEmber_Exterior_Text_WhatsPasswordAgain
	waitmessage
	playse SE_PIN
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_QuestionMark
	waitmovement 0
	waitbuttonpress
	msgbox MtEmber_Exterior_Text_FirstPasswordGoldeen
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MT_EMBER_GRUNT1, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_MT_EMBER_GRUNT2, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	call MtEmber_Exterior_EventScript_RocketsFaceDown
	msgbox MtEmber_Exterior_Text_SnoopsBeenListeningIn
	setvar VAR_MAP_SCENE_MT_EMBER_EXTERIOR, 2
	releaseall
	end

MtEmber_Exterior_EventScript_Logan::
	trainerbattle_single TRAINER_PKMN_RANGER_LOGAN, MtEmber_Exterior_Text_LoganIntro, MtEmber_Exterior_Text_LoganDefeat
	msgbox MtEmber_Exterior_Text_LoganPostBattle, MSGBOX_AUTOCLOSE
	end

MtEmber_Exterior_EventScript_Beth::
	trainerbattle_single TRAINER_PKMN_RANGER_BETH, MtEmber_Exterior_Text_BethIntro, MtEmber_Exterior_Text_BethDefeat
	msgbox MtEmber_Exterior_Text_BethPostBattle, MSGBOX_AUTOCLOSE
	end

MtEmber_Exterior_EventScript_Jocelyn::
	trainerbattle_single TRAINER_CRUSH_GIRL_JOCELYN, MtEmber_Exterior_Text_JocelynIntro, MtEmber_Exterior_Text_JocelynDefeat
	msgbox MtEmber_Exterior_Text_JocelynPostBattle, MSGBOX_AUTOCLOSE
	end

Text_ExplosionTeach::
	.string "Can you imagine?\n"
	.string "If this volcano were to erupt?\p"
	.string "The explosion would be the end of\n"
	.string "us. How terrifying is that?\p"
	.string "While we're terrified, would you\n"
	.string "like me to teach EXPLOSION?$"

Text_ExplosionDeclined::
	.string "Yeah, you're right.\n"
	.string "It is too terrifying.$"

Text_ExplosionWhichMon::
	.string "You're terribly brave!\p"
	.string "Which POKéMON should I teach\n"
	.string "EXPLOSION?$"

Text_ExplosionTaught::
	.string "Using EXPLOSION while on this\n"
	.string "volcano…\p"
	.string "What a terrifying thrill!$"

MtEmber_Exterior_Text_WellTryDiggingHere::
	.string "Over here.\n"
	.string "We'll try digging here.\p"
	.string "That treasure the ADMINS've been\n"
	.string "talking about should be here.$"

MtEmber_Exterior_Text_YoureInTheWayGetLost::
	.string "What the…?\n"
	.string "You're in the way. Get lost.$"

MtEmber_Exterior_Text_PunchedThroughAtLast::
	.string "Whew, punched through at last.\n"
	.string "Let's go treasure hunting!$"

MtEmber_Exterior_Text_WhatsPasswordAgain::
	.string "Any treasure we find, we haul back\n"
	.string "to the WAREHOUSE, understood?\p"
	.string "…Oh, and what're the passwords?\n"
	.string "At the ROCKET WAREHOUSE, I mean.$"

MtEmber_Exterior_Text_FirstPasswordGoldeen::
	.string "What, you forgot the password?\n"
	.string "There're actually two.\p"
	.string "The first one's “GOLDEEN need\n"
	.string "log.”\p"
	.string "And the second one is…$"

MtEmber_Exterior_Text_SnoopsBeenListeningIn::
	.string "Hey!\n"
	.string "This snoop's been listening in!$"

MtEmber_Exterior_Text_Grunt1Intro::
	.string "You've been eavesdropping on us,\n"
	.string "haven't you?$"

MtEmber_Exterior_Text_Grunt1Defeat::
	.string "Huh, what?$"

MtEmber_Exterior_Text_Grunt1PostBattle::
	.string "Why'd you have to win?$"

MtEmber_Exterior_Text_Grunt2Intro::
	.string "Trying to horn in on our treasure?\n"
	.string "Don't bet on it!$"

MtEmber_Exterior_Text_Grunt2Defeat::
	.string "Wait!\n"
	.string "But how?$"

MtEmber_Exterior_Text_Grunt2PostBattle::
	.string "Develop amnesia conveniently and\n"
	.string "forget everything you heard!$"

MtEmber_Exterior_Text_WellRegroupDontStepInsideThere::
	.string "What a setback…\n"
	.string "We'll have to regroup.\p"
	.string "You! Don't even think about taking\n"
	.string "a step inside here!\p"
	.string "If you know what's good for you,\n"
	.string "don't even think about this!$"

MtEmber_Exterior_Text_LoganIntro::
	.string "An active volcano is one that's\n"
	.string "erupting, or about to.$"

MtEmber_Exterior_Text_LoganDefeat::
	.string "Whew… That was hot!\n"
	.string "Sweat's erupting from me!$"

MtEmber_Exterior_Text_LoganPostBattle::
	.string "They say there're over 1,500\n"
	.string "active volcanoes in the world.\p"
	.string "Just thinking about them makes me\n"
	.string "feel all hot and gooey inside!$"

MtEmber_Exterior_Text_BethIntro::
	.string "Do you know how caves form inside\n"
	.string "volcanoes?$"

MtEmber_Exterior_Text_BethDefeat::
	.string "Atchah!\n"
	.string "You're shockingly good!$"

MtEmber_Exterior_Text_BethPostBattle::
	.string "When lava at the surface of magma\n"
	.string "hardens, and the magma inside flows\l"
	.string "out, caverns are left behind.$"

MtEmber_Exterior_Text_JocelynIntro::
	.string "I've been in training so I can mend\n"
	.string "my broken heart…\p"
	.string "It toughened me up physically at\n"
	.string "least! Hi-yah!$"

MtEmber_Exterior_Text_JocelynDefeat::
	.string "I think I tried to overdo it…$"

MtEmber_Exterior_Text_JocelynPostBattle::
	.string "The way you battle, it reminds me\n"
	.string "of the guy who dumped me…$"


MtEmber_Exterior_EventScript_Volcanion::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_VOLCANION, CRY_MODE_ENCOUNTER
        message MtEmber_Exterior_Text_Volcanion
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_VOLCANION, 70, ITEM_NONE
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, MtEmber_Exterior_EventScript_VolcanionGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MtEmber_Exterior_EventScript_VolcanionGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MtEmber_Exterior_EventScript_VolcanionRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MtEmber_Exterior_EventScript_VolcanionRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, MtEmber_Exterior_EventScript_VolcanionRan
        setflag FLAG_FOUGHT_MT_EMBER_VOLCANION
        release
        end

MtEmber_Exterior_EventScript_VolcanionGone::
        setflag FLAG_FOUGHT_MT_EMBER_VOLCANION
        goto EventScript_RemoveStaticMon
        end

MtEmber_Exterior_EventScript_VolcanionRan::
        setflag FLAG_FOUGHT_MT_EMBER_VOLCANION
        setvar VAR_0x8004, SPECIES_VOLCANION
        goto EventScript_MonFlewAway
        end

MtEmber_Exterior_Text_Volcanion::
        .string "VOLCANION released a blast of\n"
        .string "scalding steam!$"

MtEmber_Exterior_EventScript_Groudon::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
        message MtEmber_Exterior_Text_Groudon
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_GROUDON, 70, ITEM_RED_ORB
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, MtEmber_Exterior_EventScript_GroudonGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MtEmber_Exterior_EventScript_GroudonGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MtEmber_Exterior_EventScript_GroudonRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MtEmber_Exterior_EventScript_GroudonRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, MtEmber_Exterior_EventScript_GroudonRan
        setflag FLAG_FOUGHT_MT_EMBER_GROUDON
        setflag FLAG_HIDE_MT_EMBER_GROUDON
        release
        end

MtEmber_Exterior_EventScript_GroudonGone::
        setflag FLAG_FOUGHT_MT_EMBER_GROUDON
        setflag FLAG_HIDE_MT_EMBER_GROUDON
        goto EventScript_RemoveStaticMon
        end

MtEmber_Exterior_EventScript_GroudonRan::
        setflag FLAG_FOUGHT_MT_EMBER_GROUDON
        setflag FLAG_HIDE_MT_EMBER_GROUDON
        setvar VAR_0x8004, SPECIES_GROUDON
        goto EventScript_MonFlewAway
        end

MtEmber_Exterior_Text_Groudon::
        .string "Groudon!$"
MtEmber_Exterior_EventScript_BigRootGift::
        lock
        faceplayer
        goto_if_set FLAG_TUTOR_EXPLOSION, MtEmber_Exterior_EventScript_BigRootAlreadyGiven
        msgbox MtEmber_Exterior_Text_BigRootIntro, MSGBOX_DEFAULT
        checkitemspace ITEM_BIG_ROOT
        goto_if_eq VAR_RESULT, FALSE, MtEmber_Exterior_EventScript_BigRootNoRoom
        giveitem_msg MtEmber_Exterior_Text_ReceivedBigRoot, ITEM_BIG_ROOT
        setflag FLAG_TUTOR_EXPLOSION
        msgbox MtEmber_Exterior_Text_BigRootExplanation, MSGBOX_DEFAULT
        release
        end

MtEmber_Exterior_EventScript_BigRootAlreadyGiven::
        msgbox MtEmber_Exterior_Text_BigRootAlreadyGiven, MSGBOX_DEFAULT
        release
        end

MtEmber_Exterior_EventScript_BigRootNoRoom::
        msgbox MtEmber_Exterior_Text_BigRootNoRoom, MSGBOX_DEFAULT
        release
        end

MtEmber_Exterior_Text_BigRootIntro::
        .string "You've climbed a long way up\n"
        .string "MT. EMBER.\p"
        .string "Take this BIG ROOT. It may be\n"
        .string "useful on your journey.$"

MtEmber_Exterior_Text_ReceivedBigRoot::
        .string "{PLAYER} received the BIG ROOT!$"

MtEmber_Exterior_Text_BigRootExplanation::
        .string "The BIG ROOT increases the HP\n"
        .string "recovered by draining moves.$"

MtEmber_Exterior_Text_BigRootAlreadyGiven::
        .string "Put that BIG ROOT to good use.\n"
        .string "It works well with draining moves.$"

MtEmber_Exterior_Text_BigRootNoRoom::
        .string "Your BAG is full.\n"
        .string "Come back after making room.$"
