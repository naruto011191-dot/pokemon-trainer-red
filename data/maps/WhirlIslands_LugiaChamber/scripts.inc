@ Johto V4: WhirlIslands_LugiaChamber, geografia; nessuna storia o NPC
WhirlIslands_LugiaChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WhirlIslands_LugiaChamber_OnTransition
    .byte 0

WhirlIslands_LugiaChamber_OnTransition:
	clearflag FLAG_TEMP_1
	goto_if_set FLAG_GOT_SILVER_FEATHER_FROM_KAREN, WhirlIslands_LugiaChamber_HideKaren
	goto_if_defeated TRAINER_WHIRL_ISLANDS_KAREN, WhirlIslands_LugiaChamber_HideKaren
	end

WhirlIslands_LugiaChamber_HideKaren:
	setflag FLAG_TEMP_1
	end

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
	trainerbattle_single TRAINER_WHIRL_ISLANDS_KAREN, WhirlIslands_LugiaChamber_Text_KarenSeen, WhirlIslands_LugiaChamber_Text_KarenBeaten
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, WhirlIslands_LugiaChamber_EventScript_KarenEnd
	call WhirlIslands_LugiaChamber_EventScript_SilverFeather
	msgbox WhirlIslands_LugiaChamber_Text_KarenAfter
	closemessage
	removeobject LOCALID_KAREN_FIRST_BATTLE
WhirlIslands_LugiaChamber_EventScript_KarenEnd:
	release
	end

WhirlIslands_LugiaChamber_EventScript_SilverFeather::
	goto_if_set FLAG_GOT_SILVER_FEATHER_FROM_KAREN, Common_EventScript_NopReturn
	additem ITEM_SILVER_FEATHER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_GOT_SILVER_FEATHER_FROM_KAREN
	msgbox WhirlIslands_LugiaChamber_Text_FoundSilverFeather
	msgreceiveditem WhirlIslands_LugiaChamber_Text_ReceivedSilverFeather, ITEM_SILVER_FEATHER, 1, MUS_RG_OBTAIN_KEY_ITEM
	return

WhirlIslands_LugiaChamber_Text_FoundSilverFeather:
	.string "I found this feather on my search.\n"
	.string "Here. See what you make of it.$"

WhirlIslands_LugiaChamber_Text_ReceivedSilverFeather:
	.string "{PLAYER} received the SILVER FEATHER!$"

WhirlIslands_LugiaChamber_Text_KarenSeen:
	.string "I'm KAREN. I've made a name for\n"
	.string "myself battling around JOHTO.\p"
	.string "I heard LUGIA might be nearby.\n"
	.string "Call it a hunch.\p"
	.string "How about a battle?$"

WhirlIslands_LugiaChamber_Text_KarenBeaten:
	.string "You and your team fought well.$"

WhirlIslands_LugiaChamber_Text_KarenAfter:
	.string "I'm heading to the sages' office\n"
	.string "in ECRUTEAK CITY.\p"
	.string "Come see me for a rematch.$"
