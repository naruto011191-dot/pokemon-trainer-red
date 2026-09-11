FiveIsland_LostCave_Room11_Frlg_MapScripts::
	.byte 0

FiveIsland_LostCave_Room11_EventScript_Iron_Boulder::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_IRON_BOULDER, CRY_MODE_ENCOUNTER
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        setwildbattle SPECIES_IRON_BOULDER, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_LostCave_Room11_EventScript_DefeatedIronBoulder
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_LostCave_Room11_EventScript_DefeatedIronBoulder
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_LostCave_Room11_EventScript_RanFromIronBoulder
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_LostCave_Room11_EventScript_RanFromIronBoulder
        setflag FLAG_DEFEATED_IRON_BOULDER
        release
        end

FiveIsland_LostCave_Room11_EventScript_DefeatedIronBoulder::
        setflag FLAG_DEFEATED_IRON_BOULDER
        goto EventScript_RemoveStaticMon
        end

FiveIsland_LostCave_Room11_EventScript_RanFromIronBoulder::
        setvar VAR_0x8004, SPECIES_IRON_BOULDER
        goto EventScript_MonFlewAway
        end

FiveIsland_LostCave_Room11_EventScript_Iron_Crown::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_IRON_CROWN, CRY_MODE_ENCOUNTER
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        setwildbattle SPECIES_IRON_CROWN, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_LostCave_Room11_EventScript_DefeatedIronCrown
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_LostCave_Room11_EventScript_DefeatedIronCrown
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_LostCave_Room11_EventScript_RanFromIronCrown
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_LostCave_Room11_EventScript_RanFromIronCrown
        setflag FLAG_DEFEATED_IRON_CROWN
        release
        end

FiveIsland_LostCave_Room11_EventScript_DefeatedIronCrown::
        setflag FLAG_DEFEATED_IRON_CROWN
        goto EventScript_RemoveStaticMon
        end

FiveIsland_LostCave_Room11_EventScript_RanFromIronCrown::
        setvar VAR_0x8004, SPECIES_IRON_CROWN
        goto EventScript_MonFlewAway
        end
