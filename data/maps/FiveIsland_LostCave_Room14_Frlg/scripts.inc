FiveIsland_LostCave_Room14_Frlg_MapScripts::
	.byte 0

FiveIsland_LostCave_Room14_EventScript_Koraidon::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_KORAIDON, CRY_MODE_ENCOUNTER
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        setwildbattle SPECIES_KORAIDON, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_LostCave_Room14_EventScript_DefeatedKoraidon
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_LostCave_Room14_EventScript_DefeatedKoraidon
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_LostCave_Room14_EventScript_RanFromKoraidon
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_LostCave_Room14_EventScript_RanFromKoraidon
        setflag FLAG_DEFEATED_KORAIDON
        release
        end

FiveIsland_LostCave_Room14_EventScript_DefeatedKoraidon::
        setflag FLAG_DEFEATED_KORAIDON
        goto EventScript_RemoveStaticMon
        end

FiveIsland_LostCave_Room14_EventScript_RanFromKoraidon::
        setvar VAR_0x8004, SPECIES_KORAIDON
        goto EventScript_MonFlewAway
        end

FiveIsland_LostCave_Room14_EventScript_Miraidon::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_MIRAIDON, CRY_MODE_ENCOUNTER
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        setwildbattle SPECIES_MIRAIDON, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_LostCave_Room14_EventScript_DefeatedMiraidon
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_LostCave_Room14_EventScript_DefeatedMiraidon
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_LostCave_Room14_EventScript_RanFromMiraidon
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_LostCave_Room14_EventScript_RanFromMiraidon
        setflag FLAG_DEFEATED_MIRAIDON
        release
        end

FiveIsland_LostCave_Room14_EventScript_DefeatedMiraidon::
        setflag FLAG_DEFEATED_MIRAIDON
        goto EventScript_RemoveStaticMon
        end

FiveIsland_LostCave_Room14_EventScript_RanFromMiraidon::
        setvar VAR_0x8004, SPECIES_MIRAIDON
        goto EventScript_MonFlewAway
        end
