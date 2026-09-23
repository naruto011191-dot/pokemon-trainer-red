TwoIsland_CapeBrink_Frlg_MapScripts::
        map_script MAP_SCRIPT_ON_TRANSITION, TwoIsland_CapeBrink_OnTransition
        .byte 0

TwoIsland_CapeBrink_OnTransition::
        call TwoIsland_CapeBrink_EventScript_UpdatePecharunt
        end

TwoIsland_CapeBrink_EventScript_UpdatePecharunt::
        setflag FLAG_HIDE_PECHARUNT_CAPE_BRINK
        goto_if_unset FLAG_DEFEATED_NECROZMA_DAWN, TwoIsland_CapeBrink_EventScript_UpdatePecharuntReturn
        goto_if_set FLAG_DEFEATED_PECHARUNT_CAPE_BRINK, TwoIsland_CapeBrink_EventScript_UpdatePecharuntReturn
        clearflag FLAG_HIDE_PECHARUNT_CAPE_BRINK

TwoIsland_CapeBrink_EventScript_UpdatePecharuntReturn::
        return

TwoIsland_CapeBrink_EventScript_Pecharunt::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_PECHARUNT, CRY_MODE_ENCOUNTER
        message TwoIsland_CapeBrink_Text_Pecharunt
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_PECHARUNT, 80, ITEM_NONE
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, TwoIsland_CapeBrink_EventScript_PecharuntGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, TwoIsland_CapeBrink_EventScript_PecharuntGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, TwoIsland_CapeBrink_EventScript_PecharuntRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, TwoIsland_CapeBrink_EventScript_PecharuntRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, TwoIsland_CapeBrink_EventScript_PecharuntRan
        setflag FLAG_DEFEATED_PECHARUNT_CAPE_BRINK
        setflag FLAG_HIDE_PECHARUNT_CAPE_BRINK
        release
        end

TwoIsland_CapeBrink_EventScript_PecharuntGone::
        setflag FLAG_DEFEATED_PECHARUNT_CAPE_BRINK
        setflag FLAG_HIDE_PECHARUNT_CAPE_BRINK
        goto EventScript_RemoveStaticMon
        end

TwoIsland_CapeBrink_EventScript_PecharuntRan::
        setflag FLAG_DEFEATED_PECHARUNT_CAPE_BRINK
        setflag FLAG_HIDE_PECHARUNT_CAPE_BRINK
        setvar VAR_0x8004, SPECIES_PECHARUNT
        goto EventScript_MonFlewAway
        end

TwoIsland_CapeBrink_Text_Pecharunt::
        .string "Pecharunt!$"
