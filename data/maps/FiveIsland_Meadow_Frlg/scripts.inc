FiveIsland_Meadow_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, FiveIsland_Meadow_OnLoad
        map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_Meadow_OnTransition
	.byte 0

FiveIsland_Meadow_OnTransition::
        call FiveIsland_Meadow_EventScript_UpdateEnamorus
        call FiveIsland_Meadow_EventScript_UpdateGiovanniNecrozma
        end

FiveIsland_Meadow_EventScript_UpdateEnamorus::
        setflag FLAG_HIDE_FIVE_ISLAND_MEADOW_ENAMORUS
        goto_if_unset FLAG_DEFEATED_RAINBOW_CAVE_DUO, FiveIsland_Meadow_EventScript_UpdateEnamorusReturn
        goto_if_set FLAG_DEFEATED_ENAMORUS, FiveIsland_Meadow_EventScript_UpdateEnamorusReturn
        clearflag FLAG_HIDE_FIVE_ISLAND_MEADOW_ENAMORUS

FiveIsland_Meadow_EventScript_UpdateEnamorusReturn::
        return

FiveIsland_Meadow_EventScript_UpdateGiovanniNecrozma::
        setflag FLAG_HIDE_NECROZMA_DAWN
        setflag FLAG_HIDE_GIOVANNI_DAWN

        goto_if_unset FLAG_GOT_PIKACHU_KALOS_FROM_OAK, FiveIsland_Meadow_EventScript_UpdateGiovanniNecrozmaReturn
        goto_if_set FLAG_DEFEATED_NECROZMA_DAWN, FiveIsland_Meadow_EventScript_UpdateGiovanniNecrozmaReturn

        clearflag FLAG_HIDE_NECROZMA_DAWN
        clearflag FLAG_HIDE_GIOVANNI_DAWN

FiveIsland_Meadow_EventScript_UpdateGiovanniNecrozmaReturn::
        return

FiveIsland_Meadow_OnLoad::
	call_if_set FLAG_UNLOCKED_ROCKET_WAREHOUSE, FiveIsland_Meadow_EventScript_SetWarehouseDoorUnlocked
	end

FiveIsland_Meadow_EventScript_WarehouseDoor::
	lockall
	goto_if_set FLAG_UNLOCKED_ROCKET_WAREHOUSE, FiveIsland_Meadow_EventScript_WarehouseDoorAlreadyOpen
	goto_if_set FLAG_LEARNED_YES_NAH_CHANSEY, FiveIsland_Meadow_EventScript_OpenWarehouseDoor
	msgbox FiveIsland_Meadow_Text_EnteredPasswordAnotherNeeded
	releaseall
	end

FiveIsland_Meadow_EventScript_OpenWarehouseDoor::
	setflag FLAG_UNLOCKED_ROCKET_WAREHOUSE
	message FiveIsland_Meadow_Text_EnteredPasswordDoorOpened
	waitmessage
	delay 60
	call FiveIsland_Meadow_EventScript_SetWarehouseDoorUnlocked
	special DrawWholeMapView
	playse SE_PIN
	waitse
	releaseall
	end

FiveIsland_Meadow_EventScript_WarehouseDoorAlreadyOpen::
	msgbox FiveIsland_Meadow_Text_WarehouseDoorAlreadyOpen
	releaseall
	end

FiveIsland_Meadow_EventScript_SetWarehouseDoorUnlocked::
	setmetatile 12, 21, METATILE_SeviiIslands45_RocketWarehouseDoor_Unlocked, 1
	return

FiveIsland_Meadow_EventScript_Rocket1::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_49, FiveIsland_Meadow_Text_Rocket1Intro, FiveIsland_Meadow_Text_Rocket1Defeat
	msgbox FiveIsland_Meadow_Text_Rocket1PostBattle, MSGBOX_AUTOCLOSE
	end

FiveIsland_Meadow_EventScript_Rocket2::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_50, FiveIsland_Meadow_Text_Rocket2Intro, FiveIsland_Meadow_Text_Rocket2Defeat
	msgbox FiveIsland_Meadow_Text_Rocket2PostBattle, MSGBOX_AUTOCLOSE
	end

FiveIsland_Meadow_EventScript_Rocket3::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_51, FiveIsland_Meadow_Text_Rocket3Intro, FiveIsland_Meadow_Text_Rocket3Defeat
	msgbox FiveIsland_Meadow_Text_Rocket3PostBattle, MSGBOX_AUTOCLOSE
	end

@ Unused
FiveIsland_Meadow_Text_DoorNeedsTwoPasswords::
	.string "とびらを　あけるには\n"
	.string "パスワードが　2つ　いるようだ$"

FiveIsland_Meadow_Text_EnteredPasswordAnotherNeeded::
	.string "{PLAYER} entered a password.\p"
	.string "“GOLDEEN need log.”\p"
	.string "… …  … …  … …\p"
	.string "Another password is needed to\n"
	.string "open the door…$"

FiveIsland_Meadow_Text_EnteredPasswordDoorOpened::
	.string "{PLAYER} entered two passwords.\p"
	.string "“GOLDEEN need log.”\n"
	.string "“Yes, nah, CHANSEY.”\p"
	.string "… …  … …  … …\p"
	.string "The WAREHOUSE's door opened!$"

FiveIsland_Meadow_Text_WarehouseDoorAlreadyOpen::
	.string "The WAREHOUSE's door is already\n"
	.string "open.$"

FiveIsland_Meadow_Text_Rocket1Intro::
	.string "This area's strictly off-limits!\n"
	.string "Out, out!$"

FiveIsland_Meadow_Text_Rocket1Defeat::
	.string "Is this for real?$"

FiveIsland_Meadow_Text_Rocket1PostBattle::
	.string "You don't have any business here!\n"
	.string "Go home!$"

FiveIsland_Meadow_Text_Rocket2Intro::
	.string "There's nothing past here except\n"
	.string "our WAREHOUSE.\p"
	.string "So what brings you here?$"

FiveIsland_Meadow_Text_Rocket2Defeat::
	.string "That wasn't supposed to happen…$"

FiveIsland_Meadow_Text_Rocket2PostBattle::
	.string "You're wanting to know what's inside\n"
	.string "this WAREHOUSE?\p"
	.string "It's better you didn't know.\n"
	.string "For your own sake, I mean.$"

FiveIsland_Meadow_Text_Rocket3Intro::
	.string "You'd be wasting time even if you\n"
	.string "were to get by me.$"

FiveIsland_Meadow_Text_Rocket3Defeat::
	.string "Oh, that makes me furious!$"

FiveIsland_Meadow_Text_Rocket3PostBattle::
	.string "You won't be able to get in without\n"
	.string "the passwords anyway.$"



FiveIsland_Meadow_EventScript_Enamorus::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_ENAMORUS, CRY_MODE_ENCOUNTER
        message FiveIsland_Meadow_Text_Enamorus
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_ENAMORUS, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_Meadow_EventScript_EnamorusGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_Meadow_EventScript_EnamorusGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_Meadow_EventScript_EnamorusRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_Meadow_EventScript_EnamorusRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, FiveIsland_Meadow_EventScript_EnamorusRan
        setflag FLAG_DEFEATED_ENAMORUS
        setflag FLAG_HIDE_FIVE_ISLAND_MEADOW_ENAMORUS
        release
        end

FiveIsland_Meadow_EventScript_EnamorusGone::
        setflag FLAG_DEFEATED_ENAMORUS
        setflag FLAG_HIDE_FIVE_ISLAND_MEADOW_ENAMORUS
        goto EventScript_RemoveStaticMon
        end

FiveIsland_Meadow_EventScript_EnamorusRan::
        setflag FLAG_DEFEATED_ENAMORUS
        setflag FLAG_HIDE_FIVE_ISLAND_MEADOW_ENAMORUS
        setvar VAR_0x8004, SPECIES_ENAMORUS
        goto EventScript_MonFlewAway
        end

FiveIsland_Meadow_Text_Enamorus::
        .string "Enamorus!$"


FiveIsland_Meadow_EventScript_GiovanniNecrozmaTrigger::
        lockall
        goto_if_unset FLAG_GOT_PIKACHU_KALOS_FROM_OAK, FiveIsland_Meadow_EventScript_GiovanniNecrozmaEnd
        goto_if_set FLAG_DEFEATED_NECROZMA_DAWN, FiveIsland_Meadow_EventScript_GiovanniNecrozmaEnd
        applymovement LOCALID_GIOVANNI_DUSK, Common_Movement_FacePlayer
        waitmovement 0
        msgbox FiveIsland_Meadow_Text_GiovanniNecrozmaIntro
        goto FiveIsland_Meadow_EventScript_StartNecrozmaBattle

FiveIsland_Meadow_EventScript_GiovanniDawn::
        lockall
        goto_if_set FLAG_DEFEATED_NECROZMA_DAWN, FiveIsland_Meadow_EventScript_GiovanniNecrozmaEnd
        applymovement LOCALID_GIOVANNI_DUSK, Common_Movement_FacePlayer
        waitmovement 0
        msgbox FiveIsland_Meadow_Text_GiovanniNecrozmaIntro
        goto FiveIsland_Meadow_EventScript_StartNecrozmaBattle

FiveIsland_Meadow_EventScript_NecrozmaDusk::
        lockall
        goto_if_set FLAG_DEFEATED_NECROZMA_DAWN, FiveIsland_Meadow_EventScript_GiovanniNecrozmaEnd
        goto FiveIsland_Meadow_EventScript_StartNecrozmaBattle

FiveIsland_Meadow_EventScript_StartNecrozmaBattle::
        msgbox FiveIsland_Meadow_Text_LunalaBreaksFree
        waitse
        playmoncry SPECIES_LUNALA, CRY_MODE_ENCOUNTER
        message FiveIsland_Meadow_Text_LunalaCry
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_LUNALA, 80
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_Meadow_EventScript_NecrozmaDefeated
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_Meadow_EventScript_NecrozmaDefeated
        releaseall
        end

FiveIsland_Meadow_EventScript_NecrozmaDefeated::
        setflag FLAG_DEFEATED_NECROZMA_DAWN
        setflag FLAG_HIDE_NECROZMA_DAWN
        removeobject LOCALID_NECROZMA_DUSK

        msgbox FiveIsland_Meadow_Text_GiovanniDefeatedByPower
        closemessage
        playse SE_WARP_OUT
        removeobject LOCALID_GIOVANNI_DUSK
        setflag FLAG_HIDE_GIOVANNI_DAWN
        waitse
        delay 30

        msgbox FiveIsland_Meadow_Text_SixIslandRoar
        setflag FLAG_UNLOCKED_ETERNATUS_RUIN_VALLEY
        releaseall
        end

FiveIsland_Meadow_EventScript_GiovanniNecrozmaEnd::
        releaseall
        end

FiveIsland_Meadow_Text_GiovanniNecrozmaIntro::
        .string "GIOVANNI: I've been waiting for\n"
        .string "you, RED.\p"
        .string "This time, I won't merely change\n"
        .string "the fate of KANTO...\p"
        .string "I will change the fate of the\n"
        .string "entire world!\p"
        .string "Go, NECROZMA!$"

FiveIsland_Meadow_Text_NecrozmaDawn::
        .string "Necrozma!$"

FiveIsland_Meadow_Text_GiovanniDefeatedByPower::
        .string "GIOVANNI: What...?!\p"
        .string "No!\n"
        .string "This power...!$"

FiveIsland_Meadow_Text_SixIslandRoar::
        .string "A tremendous roar echoes from\n"
        .string "SIX ISLAND...$"


FiveIsland_Meadow_Text_LunalaBreaksFree::
        .string "LUNALA breaks free from\n"
        .string "NECROZMA's influence!$"

FiveIsland_Meadow_Text_LunalaCry::
        .string "Lunala!$"
