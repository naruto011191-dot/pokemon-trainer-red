BirthIsland_Exterior_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BirthIsland_Exterior_Frlg_OnTransition_WithRogue
	map_script MAP_SCRIPT_ON_RESUME, BirthIsland_Exterior_Frlg_OnResume
	map_script MAP_SCRIPT_ON_RETURN_TO_FIELD, BirthIsland_Exterior_Frlg_OnReturnToField
	.byte 0

BirthIsland_Exterior_Frlg_OnReturnToField::
	special SetDeoxysRockPalette
	end

BirthIsland_Exterior_Frlg_OnTransition_WithRogue:
	special BirthRogue_PrepareMap
	goto BirthIsland_Exterior_Frlg_OnTransition

BirthIsland_Exterior_Frlg_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_BIRTH_ISLAND_EXTERIOR
	setvar VAR_OBJ_GFX_ID_0, OBJ_EVENT_GFX_DEOXYS_N
	setvar VAR_DEOXYS_INTERACTION_STEP_COUNTER, 0
	setvar VAR_DEOXYS_INTERACTION_NUM, 0
	call_if_set FLAG_FOUGHT_DEOXYS, BirthIsland_Exterior_Frlg_EventScript_HideDeoxysAndPuzzle
	call_if_unset FLAG_FOUGHT_DEOXYS, BirthIsland_Exterior_Frlg_EventScript_TryShowDeoxysPuzzle
	end

BirthIsland_Exterior_Frlg_EventScript_HideDeoxysAndPuzzle::
	setflag FLAG_HIDE_DEOXYS
	setflag FLAG_HIDE_BIRTH_ISLAND_METEORITE
	return

BirthIsland_Exterior_Frlg_EventScript_TryShowDeoxysPuzzle::
	goto_if_set FLAG_DEOXYS_FLEW_AWAY, Common_EventScript_NopReturn
	clearflag FLAG_HIDE_BIRTH_ISLAND_METEORITE
	clearflag FLAG_DEOXYS_ROCK_COMPLETE
	return

BirthIsland_Exterior_Frlg_OnResume::
	call_if_set FLAG_SYS_CTRL_OBJ_DELETE, BirthIsland_Exterior_Frlg_EventScript_TryRemoveDeoxys
	end

BirthIsland_Exterior_Frlg_EventScript_TryRemoveDeoxys::
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, Common_EventScript_NopReturn
	removeobject LOCALID_BIRTH_ISLAND_DEOXYS
	return

BirthIsland_Exterior_Frlg_EventScript_Triangle::
	lock
	faceplayer
	special DoDeoxysRockInteraction
	switch VAR_RESULT
	case 0, BirthIsland_Exterior_EventScript_NotSolved1
	case 1, BirthIsland_Exterior_EventScript_NotSolved2
	case 2, BirthIsland_Exterior_Frlg_EventScript_Deoxys
	case 3, BirthIsland_Exterior_EventScript_NotSolved3
	end

BirthIsland_Exterior_EventScript_NotSolved1::
	release
	end

BirthIsland_Exterior_EventScript_NotSolved2::
	release
	end

BirthIsland_Exterior_EventScript_NotSolved3::
	release
	end

BirthIsland_Exterior_Frlg_EventScript_Deoxys::
	addobject LOCALID_BIRTH_ISLAND_DEOXYS
	waitse
	setfieldeffectargument 0, LOCALID_BIRTH_ISLAND_EXTERIOR_ROCK
	setfieldeffectargument 1, MAP_NUM(MAP_BIRTH_ISLAND_EXTERIOR_FRLG)
	setfieldeffectargument 2, MAP_GROUP(MAP_BIRTH_ISLAND_EXTERIOR_FRLG)
	dofieldeffect FLDEFF_DESTROY_DEOXYS_ROCK
	playbgm MUS_RG_ENCOUNTER_DEOXYS, 0
	waitfieldeffect FLDEFF_DESTROY_DEOXYS_ROCK
	applymovement LOCALID_BIRTH_ISLAND_DEOXYS, Movement_DeoxysApproach
	waitmovement 0
	waitse
	playmoncry SPECIES_DEOXYS, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setvar VAR_LAST_TALKED, LOCALID_BIRTH_ISLAND_DEOXYS
	seteventmon SPECIES_DEOXYS, 30
	setflag FLAG_SYS_CTRL_OBJ_DELETE
	special BattleSetup_StartLegendaryBattle
	clearflag FLAG_SYS_CTRL_OBJ_DELETE
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, BirthIsland_Exterior_Frlg_EventScript_DefeatedDeoxys
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, BirthIsland_Exterior_Frlg_EventScript_RanFromDeoxys
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, BirthIsland_Exterior_Frlg_EventScript_RanFromDeoxys
	setflag FLAG_FOUGHT_DEOXYS
	release
	end

BirthIsland_Exterior_Frlg_EventScript_DefeatedDeoxys::
	setflag FLAG_DEOXYS_FLEW_AWAY
	setvar VAR_0x8004, SPECIES_DEOXYS
	goto EventScript_MonFlewAway
	end

BirthIsland_Exterior_Frlg_EventScript_RanFromDeoxys::
	setvar VAR_0x8004, SPECIES_DEOXYS
	goto EventScript_MonFlewAway
	end

Movement_DeoxysApproach:
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	walk_slow_down
	step_end

BirthIsland_Exterior_Frlg_EventScript_LatiosTrigger::
        lockall
        goto_if_set FLAG_FOUGHT_BIRTH_ISLAND_LATIOS, BirthIsland_Exterior_Frlg_EventScript_LatiTriggerEnd
        applymovement LOCALID_PLAYER, Common_Movement_FaceUp
        waitmovement 0
        waitse
        playmoncry SPECIES_LATIOS, CRY_MODE_ENCOUNTER
        delay 20
        waitmoncry
        setwildbattle SPECIES_LATIOS, 50
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        setflag FLAG_FOUGHT_BIRTH_ISLAND_LATIOS
        removeobject LOCALID_LATIOS
        releaseall
        end

BirthIsland_Exterior_Frlg_EventScript_LatiasTrigger::
        lockall
        goto_if_set FLAG_FOUGHT_BIRTH_ISLAND_LATIAS, BirthIsland_Exterior_Frlg_EventScript_LatiTriggerEnd
        applymovement LOCALID_PLAYER, Common_Movement_FaceUp
        waitmovement 0
        waitse
        playmoncry SPECIES_LATIAS, CRY_MODE_ENCOUNTER
        delay 20
        waitmoncry
        setwildbattle SPECIES_LATIAS, 50
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        setflag FLAG_FOUGHT_BIRTH_ISLAND_LATIAS
        removeobject LOCALID_LATIAS
        releaseall
        end

BirthIsland_Exterior_Frlg_EventScript_LatiTriggerEnd::
        releaseall
        end

BirthIsland_Exterior_Frlg_EventScript_Rogue::
	lock
	faceplayer
	specialvar VAR_RESULT, BirthRogue_GetActiveSpecies
	goto_if_eq VAR_RESULT, SPECIES_NONE, BirthIsland_Exterior_Frlg_EventScript_RogueEnd
	playmoncry VAR_RESULT, CRY_MODE_ENCOUNTER
	waitmoncry
	msgbox BirthIsland_Exterior_Frlg_Text_RogueChallenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, BirthIsland_Exterior_Frlg_EventScript_RogueEnd
	closemessage
	specialvar VAR_RESULT, BirthRogue_StartBattle
	goto_if_eq VAR_RESULT, FALSE, BirthIsland_Exterior_Frlg_EventScript_RogueEnd
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, BirthIsland_Exterior_Frlg_EventScript_RogueEnd
	special BirthRogue_RecordVictory
	goto_if_eq VAR_RESULT, FALSE, BirthIsland_Exterior_Frlg_EventScript_RogueEnd
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_BIRTH_ISLAND_ROGUE
	fadescreen FADE_FROM_BLACK
	msgbox BirthIsland_Exterior_Frlg_Text_RogueWon
BirthIsland_Exterior_Frlg_EventScript_RogueEnd:
	release
	end

BirthIsland_Exterior_Frlg_Text_RogueChallenge:
	.string "Challenge the Rogue Pokémon?$"

BirthIsland_Exterior_Frlg_Text_RogueWon:
	.string "The strange energy faded.\n"
	.string "Report back to CELIO at the harbor.$"
