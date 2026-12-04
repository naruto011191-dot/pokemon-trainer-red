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
	call_if_unset FLAG_GOT_SILVER_FEATHER_FROM_KAREN, WhirlIslands_LugiaChamber_EventScript_SilverFeather
	msgbox WhirlIslands_LugiaChamber_Text_KarenAfter, MSGBOX_AUTOCLOSE
	end

WhirlIslands_LugiaChamber_EventScript_SilverFeather:
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Common_EventScript_NopReturn
	additem ITEM_SILVER_FEATHER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_GOT_SILVER_FEATHER_FROM_KAREN
	msgbox WhirlIslands_LugiaChamber_Text_FoundSilverFeather
	msgreceiveditem WhirlIslands_LugiaChamber_Text_ReceivedSilverFeather, ITEM_SILVER_FEATHER, 1, MUS_RG_OBTAIN_KEY_ITEM
	return

WhirlIslands_LugiaChamber_Text_FoundSilverFeather:
	.string "Lugia is gone, but it left this\n"
	.string "feather behind. You can have it.$"

WhirlIslands_LugiaChamber_Text_ReceivedSilverFeather:
	.string "{PLAYER} received the SILVER FEATHER!$"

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
