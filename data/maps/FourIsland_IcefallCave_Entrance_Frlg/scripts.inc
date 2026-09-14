FourIsland_IcefallCave_Entrance_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FourIsland_IcefallCave_Entrance_OnTransition
	.byte 0

FourIsland_IcefallCave_Entrance_OnTransition::
        setworldmapflag FLAG_WORLD_MAP_FOUR_ISLAND_ICEFALL_CAVE_ENTRANCE
        call FourIsland_IcefallCave_Entrance_EventScript_UpdateTerapagos
        end

FourIsland_IcefallCave_Entrance_EventScript_UpdateTerapagos::
        setflag FLAG_HIDE_ICEFALL_TERAPAGOS
        goto_if_unset FLAG_DEFEATED_NECROZMA_DAWN, FourIsland_IcefallCave_Entrance_EventScript_UpdateTerapagosReturn
        goto_if_set FLAG_DEFEATED_TERAPAGOS, FourIsland_IcefallCave_Entrance_EventScript_UpdateTerapagosReturn
        clearflag FLAG_HIDE_ICEFALL_TERAPAGOS

FourIsland_IcefallCave_Entrance_EventScript_UpdateTerapagosReturn::
        return


FourIsland_IcefallCave_Entrance_EventScript_Terapagos::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_TERAPAGOS, CRY_MODE_ENCOUNTER
        message FourIsland_IcefallCave_Entrance_Text_Terapagos
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_TERAPAGOS, 80
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FourIsland_IcefallCave_Entrance_EventScript_TerapagosGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FourIsland_IcefallCave_Entrance_EventScript_TerapagosGone
        release
        end

FourIsland_IcefallCave_Entrance_EventScript_TerapagosGone::
        setflag FLAG_DEFEATED_TERAPAGOS
        setflag FLAG_HIDE_ICEFALL_TERAPAGOS
        goto EventScript_RemoveStaticMon
        end

FourIsland_IcefallCave_Entrance_Text_Terapagos::
        .string "Terapagos!$"
