BellchimeTrail_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BellchimeTrail_UpdateDayNight
	.byte 0

BellchimeTrail_UpdateDayNight:
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, BellchimeTrail_ShowNightPokemon
	setflag FLAG_TEMP_1E
	end

BellchimeTrail_ShowNightPokemon:
	setflag FLAG_TEMP_1F
	end

BellchimeTrail_EventScript_Morty::
	msgbox BellchimeTrail_Text_Morty, MSGBOX_NPC
	end

BellchimeTrail_Text_Morty:
	.string "They say HO-OH once descended\n"
	.string "from the sky above this tower.\p"
	.string "I still come here to watch for\n"
	.string "the colors of its wings.$"
