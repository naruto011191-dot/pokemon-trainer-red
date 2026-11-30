SafariZone1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WildLand_OnTransition
	.byte 0

WildLand_OnTransition::
	special WildLandTotem_PrepareMap
	end

WildLand_EventScript_Totem::
	lock
	specialvar VAR_RESULT, Special_GetWildLandTotemProfile
	goto_if_eq VAR_RESULT, TOTEM_PROFILE_COUNT, WildLand_EventScript_TotemEnd
	startwildlandtotembattle VAR_RESULT
	goto_if_eq VAR_RESULT, FALSE, WildLand_EventScript_TotemNeedsParty
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, WildLand_EventScript_TotemWon
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, WildLand_EventScript_TotemWon
WildLand_EventScript_TotemEnd:
	release
	end

WildLand_EventScript_TotemWon:
	special Special_RecordWildLandTotemVictory
	removeobject VAR_LAST_TALKED
	goto WildLand_EventScript_TotemEnd

WildLand_EventScript_TotemNeedsParty:
	msgbox WildLand_Text_TotemNeedsParty, MSGBOX_DEFAULT
	goto WildLand_EventScript_TotemEnd

WildLand_Text_TotemNeedsParty:
	.string "You need a Pokémon that can battle.$"
