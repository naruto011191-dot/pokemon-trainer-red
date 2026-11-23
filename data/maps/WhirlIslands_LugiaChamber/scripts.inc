@ Johto V4: WhirlIslands_LugiaChamber, geografia; nessuna storia o NPC
WhirlIslands_LugiaChamber_MapScripts::
    .byte 0

WhirlIslands_LugiaChamber_EventScript_Lapras::
	lock
	faceplayer
	playmoncry SPECIES_LAPRAS, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_LAPRAS, 60
	special SetScriptedWildMonShiny
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, WhirlIslands_LugiaChamber_EventScript_LaprasCaught
	release
	end

WhirlIslands_LugiaChamber_EventScript_LaprasCaught:
	setflag FLAG_WHIRL_ISLANDS_LAPRAS_CAUGHT
	removeobject VAR_LAST_TALKED
	return

WhirlIslands_LugiaChamber_EventScript_Karen::
	cleartrainerflag TRAINER_WHIRL_ISLANDS_KAREN
	trainerbattle_single TRAINER_WHIRL_ISLANDS_KAREN, WhirlIslands_LugiaChamber_Text_KarenSeen, WhirlIslands_LugiaChamber_Text_KarenBeaten
	msgbox WhirlIslands_LugiaChamber_Text_KarenAfter, MSGBOX_AUTOCLOSE
	end

WhirlIslands_LugiaChamber_Text_KarenSeen:
	.string "I'm KAREN of the ELITE FOUR.\p"
	.string "I like the quiet down here.\n"
	.string "Let's see how well your team\l"
	.string "handles my Dark-type POKéMON.$"

WhirlIslands_LugiaChamber_Text_KarenBeaten:
	.string "You and your team fought well.$"

WhirlIslands_LugiaChamber_Text_KarenAfter:
	.string "I chose my team because I love\n"
	.string "battling with these POKéMON.\p"
	.string "I get the feeling you did, too.$"
