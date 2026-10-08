CeladonCity_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeladonCity_OnTransition
	.byte 0

CeladonCity_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_CELADON_CITY
	end

CeladonCity_EventScript_LittleGirl::
	msgbox CeladonCity_Text_GotMyKoffingInCinnabar, MSGBOX_NPC
	end

CeladonCity_EventScript_OldMan1::
	lock
	msgbox CeladonCity_Text_GymIsGreatFullOfWomen
	release
	end

CeladonCity_EventScript_Woman::
	msgbox CeladonCity_Text_GameCornerIsBadForCitysImage, MSGBOX_NPC
	end

CeladonCity_EventScript_OldMan2::
	msgbox CeladonCity_Text_BlewItAllAtSlots, MSGBOX_NPC
	end

CeladonCity_EventScript_SoftboiledTutor::
        lock
        faceplayer
        msgbox CeladonCity_Text_HyperTrainerIntro, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, CeladonCity_EventScript_HyperTrainerExit

CeladonCity_EventScript_HyperTrainerChooseMon::
        msgbox CeladonCity_Text_HyperTrainerChooseMon, MSGBOX_DEFAULT
        special ChoosePartyMon
        waitstate
        goto_if_ge VAR_0x8004, PARTY_SIZE, CeladonCity_EventScript_HyperTrainerExit

        special IsSelectedMonEgg
        goto_if_eq VAR_RESULT, TRUE, CeladonCity_EventScript_HyperTrainerEgg

CeladonCity_EventScript_HyperTrainerStatMenu::
        msgbox CeladonCity_Text_HyperTrainerChooseStat, MSGBOX_DEFAULT
        multichoice 17, 0, MULTI_CELADON_HYPER_TRAIN, FALSE
        switch VAR_RESULT
        case 0, CeladonCity_EventScript_HyperTrainerHP
        case 1, CeladonCity_EventScript_HyperTrainerAttack
        case 2, CeladonCity_EventScript_HyperTrainerDefense
        case 3, CeladonCity_EventScript_HyperTrainerSpAttack
        case 4, CeladonCity_EventScript_HyperTrainerSpDefense
        case 5, CeladonCity_EventScript_HyperTrainerSpeed
        case 6, CeladonCity_EventScript_HyperTrainerExit
        case MULTI_B_PRESSED, CeladonCity_EventScript_HyperTrainerExit
        goto CeladonCity_EventScript_HyperTrainerExit

CeladonCity_EventScript_HyperTrainerHP::
        canhypertrain STAT_HP, VAR_0x8004
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_EventScript_HyperTrainerCantImprove
        setvar VAR_TEMP_1, 0
        goto CeladonCity_EventScript_HyperTrainerCheckCandy

CeladonCity_EventScript_HyperTrainerAttack::
        canhypertrain STAT_ATK, VAR_0x8004
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_EventScript_HyperTrainerCantImprove
        setvar VAR_TEMP_1, 1
        goto CeladonCity_EventScript_HyperTrainerCheckCandy

CeladonCity_EventScript_HyperTrainerDefense::
        canhypertrain STAT_DEF, VAR_0x8004
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_EventScript_HyperTrainerCantImprove
        setvar VAR_TEMP_1, 2
        goto CeladonCity_EventScript_HyperTrainerCheckCandy

CeladonCity_EventScript_HyperTrainerSpAttack::
        canhypertrain STAT_SPATK, VAR_0x8004
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_EventScript_HyperTrainerCantImprove
        setvar VAR_TEMP_1, 3
        goto CeladonCity_EventScript_HyperTrainerCheckCandy

CeladonCity_EventScript_HyperTrainerSpDefense::
        canhypertrain STAT_SPDEF, VAR_0x8004
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_EventScript_HyperTrainerCantImprove
        setvar VAR_TEMP_1, 4
        goto CeladonCity_EventScript_HyperTrainerCheckCandy

CeladonCity_EventScript_HyperTrainerSpeed::
        canhypertrain STAT_SPEED, VAR_0x8004
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_EventScript_HyperTrainerCantImprove
        setvar VAR_TEMP_1, 5

CeladonCity_EventScript_HyperTrainerCheckCandy::
        checkitem ITEM_RARE_CANDY
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_EventScript_HyperTrainerNoCandy

        msgbox CeladonCity_Text_HyperTrainerConfirm, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, CeladonCity_EventScript_HyperTrainerStatMenu

        removeitem ITEM_RARE_CANDY
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_EventScript_HyperTrainerNoCandy

        switch VAR_TEMP_1
        case 0, CeladonCity_EventScript_HyperTrainerApplyHP
        case 1, CeladonCity_EventScript_HyperTrainerApplyAttack
        case 2, CeladonCity_EventScript_HyperTrainerApplyDefense
        case 3, CeladonCity_EventScript_HyperTrainerApplySpAttack
        case 4, CeladonCity_EventScript_HyperTrainerApplySpDefense
        case 5, CeladonCity_EventScript_HyperTrainerApplySpeed
        goto CeladonCity_EventScript_HyperTrainerExit

CeladonCity_EventScript_HyperTrainerApplyHP::
        hypertrain STAT_HP, VAR_0x8004
        goto CeladonCity_EventScript_HyperTrainerSuccess

CeladonCity_EventScript_HyperTrainerApplyAttack::
        hypertrain STAT_ATK, VAR_0x8004
        goto CeladonCity_EventScript_HyperTrainerSuccess

CeladonCity_EventScript_HyperTrainerApplyDefense::
        hypertrain STAT_DEF, VAR_0x8004
        goto CeladonCity_EventScript_HyperTrainerSuccess

CeladonCity_EventScript_HyperTrainerApplySpAttack::
        hypertrain STAT_SPATK, VAR_0x8004
        goto CeladonCity_EventScript_HyperTrainerSuccess

CeladonCity_EventScript_HyperTrainerApplySpDefense::
        hypertrain STAT_SPDEF, VAR_0x8004
        goto CeladonCity_EventScript_HyperTrainerSuccess

CeladonCity_EventScript_HyperTrainerApplySpeed::
        hypertrain STAT_SPEED, VAR_0x8004

CeladonCity_EventScript_HyperTrainerSuccess::
        msgbox CeladonCity_Text_HyperTrainerSuccess, MSGBOX_DEFAULT
        goto CeladonCity_EventScript_HyperTrainerStatMenu

CeladonCity_EventScript_HyperTrainerCantImprove::
        msgbox CeladonCity_Text_HyperTrainerCantImprove, MSGBOX_DEFAULT
        goto CeladonCity_EventScript_HyperTrainerStatMenu

CeladonCity_EventScript_HyperTrainerNoCandy::
        msgbox CeladonCity_Text_HyperTrainerNoCandy, MSGBOX_DEFAULT
        goto CeladonCity_EventScript_HyperTrainerStatMenu

CeladonCity_EventScript_HyperTrainerEgg::
        msgbox CeladonCity_Text_HyperTrainerEgg, MSGBOX_DEFAULT
        goto CeladonCity_EventScript_HyperTrainerChooseMon

CeladonCity_EventScript_HyperTrainerExit::
        msgbox CeladonCity_Text_HyperTrainerGoodbye, MSGBOX_DEFAULT
        release
        end

CeladonCity_Text_HyperTrainerIntro::
        .string "I can draw out a POKéMON's\n"
        .string "hidden potential.\p"
        .string "One RARE CANDY lets me Hyper\n"
        .string "Train one stat. Interested?$"

CeladonCity_Text_HyperTrainerChooseMon::
        .string "Choose a POKéMON from your\n"
        .string "party.$"

CeladonCity_Text_HyperTrainerChooseStat::
        .string "Which stat should I Hyper\n"
        .string "Train?$"

CeladonCity_Text_HyperTrainerConfirm::
        .string "That will cost one RARE CANDY.\n"
        .string "Shall I proceed?$"

CeladonCity_Text_HyperTrainerSuccess::
        .string "Excellent! That stat has been\n"
        .string "Hyper Trained!$"

CeladonCity_Text_HyperTrainerCantImprove::
        .string "That stat can't be improved\n"
        .string "any further.$"

CeladonCity_Text_HyperTrainerNoCandy::
        .string "You'll need a RARE CANDY for\n"
        .string "my training.$"

CeladonCity_Text_HyperTrainerEgg::
        .string "I can't Hyper Train an EGG.\n"
        .string "Choose another POKéMON.$"

CeladonCity_Text_HyperTrainerGoodbye::
        .string "Come back whenever you want to\n"
        .string "train another stat.$"


CeladonCity_EventScript_FatMan::
	lock
	faceplayer
	msgbox CeladonCity_Text_MyTrustedPalPoliwrath
	closemessage
	applymovement LOCALID_CELADON_FAT_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CeladonCity_EventScript_Poliwrath::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_POLIWRATH, CRY_MODE_NORMAL
	msgbox CeladonCity_Text_Poliwrath
	closemessage
	waitmoncry
	applymovement LOCALID_CELADON_POLIWRATH, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

CeladonCity_EventScript_RocketGrunt1::
	msgbox CeladonCity_Text_KeepOutOfTeamRocketsWay, MSGBOX_NPC
	end

CeladonCity_EventScript_RocketGrunt2::
	msgbox CeladonCity_Text_GetLostOrIllPunchYou, MSGBOX_NPC
	end

CeladonCity_EventScript_Boy::
	msgbox CeladonCity_Text_ScaldedTongueOnTea, MSGBOX_NPC
	end

CeladonCity_EventScript_SilphCoScientist::
	msgbox CeladonCity_Text_SomeoneStoleSilphScope, MSGBOX_NPC
	end

CeladonCity_EventScript_TrainerTips1::
	msgbox CeladonCity_Text_ExplainXAccuracyDireHit, MSGBOX_SIGN
	end

CeladonCity_EventScript_CitySign::
	msgbox CeladonCity_Text_CitySign, MSGBOX_SIGN
	end

CeladonCity_EventScript_GymSign::
	lockall
	famechecker FAMECHECKER_ERIKA, 0
	msgbox CeladonCity_Text_GymSign
	releaseall
	end

CeladonCity_EventScript_MansionSign::
	msgbox CeladonCity_Text_MansionSign, MSGBOX_SIGN
	end

CeladonCity_EventScript_DeptStoreSign::
	msgbox CeladonCity_Text_DeptStoreSign, MSGBOX_SIGN
	end

CeladonCity_EventScript_TrainerTips2::
	msgbox CeladonCity_Text_GuardSpecProtectsFromStatus, MSGBOX_SIGN
	end

CeladonCity_EventScript_PrizeExchangeSign::
	msgbox CeladonCity_Text_PrizeExchangeSign, MSGBOX_SIGN
	end

CeladonCity_EventScript_GameCornerSign::
	msgbox CeladonCity_Text_GameCornerSign, MSGBOX_SIGN
	end

CeladonCity_Text_GotMyKoffingInCinnabar::
	.string "I got my KOFFING in CINNABAR.\p"
	.string "It's usually nice, but it breathes\n"
	.string "poison when it's angry.$"

CeladonCity_Text_GymIsGreatFullOfWomen::
	.string "Heheh! This GYM is great!\n"
	.string "It's full of women!$"

CeladonCity_Text_GameCornerIsBadForCitysImage::
	.string "CELADON takes pride in its efforts\n"
	.string "to keep the city beautiful.\p"
	.string "That's why the new GAME CORNER is\n"
	.string "bad for our city's image.$"

CeladonCity_Text_BlewItAllAtSlots::
	.string "Moan…\n"
	.string "I blew it all at the slots!\p"
	.string "I knew I should have cashed in my\n"
	.string "COINS for prizes!$"

CeladonCity_Text_MyTrustedPalPoliwrath::
	.string "This is my trusted pal, POLIWRATH.\p"
	.string "It evolved from a POLIWHIRL when\n"
	.string "I used a WATER STONE.$"

CeladonCity_Text_Poliwrath::
	.string "POLIWRATH: Ribi ribit!$"

CeladonCity_Text_GetLostOrIllPunchYou::
	.string "What are you staring at?\n"
	.string "Get lost, or I'll punch you.$"

CeladonCity_Text_KeepOutOfTeamRocketsWay::
	.string "Keep out of TEAM ROCKET's way!$"

CeladonCity_Text_ExplainXAccuracyDireHit::
	.string "TRAINER TIPS\p"
	.string "X ACCURACY boosts the accuracy of\n"
	.string "techniques.\p"
	.string "DIRE HIT jacks up the likelihood\n"
	.string "of critical hits.\p"
	.string "Get your items at the CELADON\n"
	.string "DEPT. STORE!$"

CeladonCity_Text_CitySign::
	.string "CELADON CITY\n"
	.string "The City of Rainbow Dreams$"

CeladonCity_Text_GymSign::
	.string "CELADON CITY POKéMON GYM\n"
	.string "LEADER: ERIKA\l"
	.string "The Nature-Loving Princess!$"

CeladonCity_Text_MansionSign::
	.string "CELADON MANSION$"

CeladonCity_Text_DeptStoreSign::
	.string "Find what you need at the\n"
	.string "CELADON DEPT. STORE!$"

CeladonCity_Text_GuardSpecProtectsFromStatus::
	.string "TRAINER TIPS\p"
	.string "GUARD SPEC. protects POKéMON\n"
	.string "from status-reduction moves during\l"
	.string "battle.\p"
	.string "Get your items at the\n"
	.string "CELADON DEPT. STORE!$"

CeladonCity_Text_PrizeExchangeSign::
	.string "COINS exchanged for prizes!\n"
	.string "PRIZE EXCHANGE$"

CeladonCity_Text_GameCornerSign::
	.string "ROCKET GAME CORNER\n"
	.string "The playground for grown-ups!$"

CeladonCity_Text_ScaldedTongueOnTea::
	.string "Aaaagh, ow…\n"
	.string "I scalded my tongue!\p"
	.string "This nice old lady in the MANSION\n"
	.string "gave me some TEA.\p"
	.string "But it was boiling hot!\n"
	.string "Gotta cool it to drink it.$"

Text_SoftboiledTeach::
	.string "Hello, there!\p"
	.string "I've seen you about, but I never\n"
	.string "had a chance to chat.\p"
	.string "It must be good luck that brought\n"
	.string "us together finally.\p"
	.string "I'd like to celebrate by teaching\n"
	.string "you the move SOFTBOILED.$"

Text_SoftboiledDeclined::
	.string "I'll always be keeping an eye out\n"
	.string "for you.\p"
	.string "I hope we can chat again.$"

Text_SoftboiledWhichMon::
	.string "So, who's the POKéMON that gets\n"
	.string "the chance to learn SOFTBOILED?$"

Text_SoftboiledTaught::
	.string "I wish you the best of luck!$"

CeladonCity_Text_SomeoneStoleSilphScope::
	.string "Oh, what am I to do…\p"
	.string "Someone stole our SILPH SCOPE.\p"
	.string "The thief came running this way,\n"
	.string "I'm sure of it.\p"
	.string "But I lost sight of him!\n"
	.string "Where'd he go?$"

