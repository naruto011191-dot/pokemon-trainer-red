LakeOfRage_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeOfRage_UpdateTide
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
