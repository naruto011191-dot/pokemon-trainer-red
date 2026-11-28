LakeOfRage_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeOfRage_UpdateTide
	map_script MAP_SCRIPT_ON_LOAD, LakeOfRage_OnLoad
	.byte 0

LakeOfRage_UpdateTide:
	setflag FLAG_VISITED_JOHTO_LAKE_OF_RAGE
	gettime
	goto_if_lt VAR_0x8000, 3, LakeOfRage_EndTideUpdate
	goto_if_lt VAR_0x8000, 9, LakeOfRage_SetLowTide
	goto_if_lt VAR_0x8000, 15, LakeOfRage_EndTideUpdate
	goto_if_lt VAR_0x8000, 21, LakeOfRage_SetLowTide
LakeOfRage_EndTideUpdate:
	end

LakeOfRage_SetLowTide:
	setmaplayoutindex LAYOUT_LAKE_OF_RAGE_LOW_TIDE
	setweather WEATHER_NONE
	end

LakeOfRage_OnLoad::
	special UpdateLakeOfRageDondozo
	end

LakeOfRage_EventScript_Dondozo::
	lock
	faceplayer
	playmoncry SPECIES_DONDOZO, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_DONDOZO, 30
	special SetScriptedWildMonShiny
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, LakeOfRage_RemoveDondozo
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, LakeOfRage_RemoveDondozo
	release
	end

LakeOfRage_RemoveDondozo:
	setflag FLAG_HIDE_LAKE_OF_RAGE_DONDOZO
	removeobject VAR_LAST_TALKED
	release
	end
