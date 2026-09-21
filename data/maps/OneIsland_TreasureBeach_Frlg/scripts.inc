OneIsland_TreasureBeach_Frlg_MapScripts::
	        map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_TreasureBeach_OnTransition
.byte 0

OneIsland_TreasureBeach_OnTransition::
        call OneIsland_TreasureBeach_EventScript_UpdateNecrozma
        end

OneIsland_TreasureBeach_EventScript_UpdateNecrozma::
        setflag FLAG_HIDE_TREASURE_BEACH_NECROZMA
        goto_if_unset FLAG_DEFEATED_NECROZMA_DAWN, OneIsland_TreasureBeach_EventScript_UpdateNecrozmaReturn
        goto_if_set FLAG_DEFEATED_TREASURE_BEACH_NECROZMA, OneIsland_TreasureBeach_EventScript_UpdateNecrozmaReturn
        clearflag FLAG_HIDE_TREASURE_BEACH_NECROZMA

OneIsland_TreasureBeach_EventScript_UpdateNecrozmaReturn::
        return

OneIsland_TreasureBeach_EventScript_Boy::
	msgbox OneIsland_TreasureBeach_Text_GoodThingsWashUpOnBeach, MSGBOX_NPC
	end

OneIsland_TreasureBeach_Text_AmaraIntro::
	.string "Lying back, rocked by the waves…\n"
	.string "It's exquisite.$"

OneIsland_TreasureBeach_Text_AmaraDefeat::
	.string "I lost…\n"
	.string "It feels awful.$"

OneIsland_TreasureBeach_Text_AmaraPostBattle::
	.string "The sea is pleasantly warm in these\n"
	.string "parts.$"

OneIsland_TreasureBeach_Text_GoodThingsWashUpOnBeach::
	.string "Good things get washed up by the\n"
	.string "ocean current onto this beach.\p"
	.string "That's why I often come here for\n"
	.string "some beachcombing.$"

OneIsland_TreasureBeach_EventScript_Necrozma::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_NECROZMA, CRY_MODE_ENCOUNTER
        message OneIsland_TreasureBeach_Text_Necrozma
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_NECROZMA, 80, ITEM_NONE
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_TreasureBeach_EventScript_NecrozmaGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_TreasureBeach_EventScript_NecrozmaGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, OneIsland_TreasureBeach_EventScript_NecrozmaRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, OneIsland_TreasureBeach_EventScript_NecrozmaRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, OneIsland_TreasureBeach_EventScript_NecrozmaRan
        setflag FLAG_DEFEATED_TREASURE_BEACH_NECROZMA
        setflag FLAG_HIDE_TREASURE_BEACH_NECROZMA
        release
        end

OneIsland_TreasureBeach_EventScript_NecrozmaGone::
        setflag FLAG_DEFEATED_TREASURE_BEACH_NECROZMA
        setflag FLAG_HIDE_TREASURE_BEACH_NECROZMA
        goto EventScript_RemoveStaticMon
        end

OneIsland_TreasureBeach_EventScript_NecrozmaRan::
        setflag FLAG_DEFEATED_TREASURE_BEACH_NECROZMA
        setflag FLAG_HIDE_TREASURE_BEACH_NECROZMA
        setvar VAR_0x8004, SPECIES_NECROZMA
        goto EventScript_MonFlewAway
        end

OneIsland_TreasureBeach_Text_Necrozma::
        .string "Necrozma!$"
