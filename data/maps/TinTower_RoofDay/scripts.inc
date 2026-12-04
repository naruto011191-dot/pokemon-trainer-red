TinTower_RoofDay_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TinTower_RoofDay_OnTransition
	.byte 0

TinTower_RoofDay_OnTransition:
	clearflag FLAG_TEMP_1
	goto_if_set FLAG_GOT_RAINBOW_FEATHER_FROM_WILL, TinTower_RoofDay_HideWill
	goto_if_defeated TRAINER_TIN_TOWER_WILL, TinTower_RoofDay_HideWill
	end

TinTower_RoofDay_HideWill:
	setflag FLAG_TEMP_1
	end

TinTower_RoofDay_EventScript_Will::
	trainerbattle_single TRAINER_TIN_TOWER_WILL, TinTower_RoofDay_Text_WillSeen, TinTower_RoofDay_Text_WillBeaten
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, TinTower_RoofDay_EventScript_WillEnd
	call TinTower_RoofDay_EventScript_RainbowFeather
	msgbox TinTower_RoofDay_Text_WillAfter
	closemessage
	removeobject LOCALID_WILL_FIRST_BATTLE
TinTower_RoofDay_EventScript_WillEnd:
	release
	end

TinTower_RoofDay_EventScript_RainbowFeather::
	goto_if_set FLAG_GOT_RAINBOW_FEATHER_FROM_WILL, Common_EventScript_NopReturn
	additem ITEM_RAINBOW_FEATHER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_GOT_RAINBOW_FEATHER_FROM_WILL
	msgbox TinTower_RoofDay_Text_FoundRainbowFeather
	msgreceiveditem TinTower_RoofDay_Text_ReceivedRainbowFeather, ITEM_RAINBOW_FEATHER, 1, MUS_RG_OBTAIN_KEY_ITEM
	return

TinTower_RoofDay_Text_FoundRainbowFeather:
	.string "I found this feather while looking.\n"
	.string "Maybe you'll make more of it.$"

TinTower_RoofDay_Text_ReceivedRainbowFeather:
	.string "{PLAYER} received the RAINBOW FEATHER!$"

TinTower_RoofDay_Text_WillSeen:
	.string "I'm WILL. You might know me from\n"
	.string "my battles around JOHTO.\p"
	.string "I heard rumors about HO-OH.\n"
	.string "I came to see for myself.\p"
	.string "Care for a battle while we wait?$"

TinTower_RoofDay_Text_WillBeaten:
	.string "Your focus held to the very end.$"

TinTower_RoofDay_Text_WillAfter:
	.string "I'll be at the sages' office in\n"
	.string "ECRUTEAK CITY.\p"
	.string "Come see me for a rematch.$"
