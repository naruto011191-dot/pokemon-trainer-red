FiveIsland_LostCave_Room13_Frlg_MapScripts::
	.byte 0

FiveIsland_LostCave_Room13_EventScript_WalkingWake::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_WALKING_WAKE, CRY_MODE_ENCOUNTER
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        setwildbattle SPECIES_WALKING_WAKE, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_LostCave_Room13_EventScript_DefeatedWalkingWake
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_LostCave_Room13_EventScript_DefeatedWalkingWake
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_LostCave_Room13_EventScript_RanFromWalkingWake
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_LostCave_Room13_EventScript_RanFromWalkingWake
        setflag FLAG_DEFEATED_WALKING_WAKE
        release
        end

FiveIsland_LostCave_Room13_EventScript_DefeatedWalkingWake::
        setflag FLAG_DEFEATED_WALKING_WAKE
        goto EventScript_RemoveStaticMon
        end

FiveIsland_LostCave_Room13_EventScript_RanFromWalkingWake::
        setvar VAR_0x8004, SPECIES_WALKING_WAKE
        goto EventScript_MonFlewAway
        end

FiveIsland_LostCave_Room13_EventScript_Iron_Leaves::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_IRON_LEAVES, CRY_MODE_ENCOUNTER
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        setwildbattle SPECIES_IRON_LEAVES, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_LostCave_Room13_EventScript_DefeatedIronLeaves
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_LostCave_Room13_EventScript_DefeatedIronLeaves
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_LostCave_Room13_EventScript_RanFromIronLeaves
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_LostCave_Room13_EventScript_RanFromIronLeaves
        setflag FLAG_DEFEATED_IRON_LEAVES
        release
        end

FiveIsland_LostCave_Room13_EventScript_DefeatedIronLeaves::
        setflag FLAG_DEFEATED_IRON_LEAVES
        goto EventScript_RemoveStaticMon
        end

FiveIsland_LostCave_Room13_EventScript_RanFromIronLeaves::
        setvar VAR_0x8004, SPECIES_IRON_LEAVES
        goto EventScript_MonFlewAway
        end
