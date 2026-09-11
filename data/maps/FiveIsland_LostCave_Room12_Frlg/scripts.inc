FiveIsland_LostCave_Room12_Frlg_MapScripts::
	.byte 0

FiveIsland_LostCave_Room12_EventScript_Gouging_Fire::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_GOUGING_FIRE, CRY_MODE_ENCOUNTER
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        setwildbattle SPECIES_GOUGING_FIRE, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_LostCave_Room12_EventScript_DefeatedGougingFire
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_LostCave_Room12_EventScript_DefeatedGougingFire
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_LostCave_Room12_EventScript_RanFromGougingFire
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_LostCave_Room12_EventScript_RanFromGougingFire
        setflag FLAG_DEFEATED_GOUGING_FIRE
        release
        end

FiveIsland_LostCave_Room12_EventScript_DefeatedGougingFire::
        setflag FLAG_DEFEATED_GOUGING_FIRE
        goto EventScript_RemoveStaticMon
        end

FiveIsland_LostCave_Room12_EventScript_RanFromGougingFire::
        setvar VAR_0x8004, SPECIES_GOUGING_FIRE
        goto EventScript_MonFlewAway
        end

FiveIsland_LostCave_Room12_EventScript_Raging_Bolt::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_RAGING_BOLT, CRY_MODE_ENCOUNTER
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        setwildbattle SPECIES_RAGING_BOLT, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_LostCave_Room12_EventScript_DefeatedRagingBolt
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_LostCave_Room12_EventScript_DefeatedRagingBolt
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_LostCave_Room12_EventScript_RanFromRagingBolt
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_LostCave_Room12_EventScript_RanFromRagingBolt
        setflag FLAG_DEFEATED_RAGING_BOLT
        release
        end

FiveIsland_LostCave_Room12_EventScript_DefeatedRagingBolt::
        setflag FLAG_DEFEATED_RAGING_BOLT
        goto EventScript_RemoveStaticMon
        end

FiveIsland_LostCave_Room12_EventScript_RanFromRagingBolt::
        setvar VAR_0x8004, SPECIES_RAGING_BOLT
        goto EventScript_MonFlewAway
        end
