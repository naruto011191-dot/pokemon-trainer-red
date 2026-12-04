TinTower_RoofDay_MapScripts::
	.byte 0

TinTower_RoofDay_EventScript_Will::
	cleartrainerflag TRAINER_TIN_TOWER_WILL
	trainerbattle_single TRAINER_TIN_TOWER_WILL, TinTower_RoofDay_Text_WillSeen, TinTower_RoofDay_Text_WillBeaten
	call_if_unset FLAG_GOT_RAINBOW_FEATHER_FROM_WILL, TinTower_RoofDay_EventScript_RainbowFeather
	msgbox TinTower_RoofDay_Text_WillAfter, MSGBOX_AUTOCLOSE
	end

TinTower_RoofDay_EventScript_RainbowFeather:
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Common_EventScript_NopReturn
	additem ITEM_RAINBOW_FEATHER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	setflag FLAG_GOT_RAINBOW_FEATHER_FROM_WILL
	msgbox TinTower_RoofDay_Text_FoundRainbowFeather
	msgreceiveditem TinTower_RoofDay_Text_ReceivedRainbowFeather, ITEM_RAINBOW_FEATHER, 1, MUS_RG_OBTAIN_KEY_ITEM
	return

TinTower_RoofDay_Text_FoundRainbowFeather:
	.string "Ho-Oh is gone, but I found this\n"
	.string "feather up here. You should take it.$"

TinTower_RoofDay_Text_ReceivedRainbowFeather:
	.string "{PLAYER} received the RAINBOW FEATHER!$"

TinTower_RoofDay_Text_WillSeen:
	.string "I'm WILL of the ELITE FOUR.\p"
	.string "I came here to clear my mind.\n"
	.string "Care to test your focus against\l"
	.string "my Psychic-type POKéMON?$"

TinTower_RoofDay_Text_WillBeaten:
	.string "Your focus held to the very end.$"

TinTower_RoofDay_Text_WillAfter:
	.string "Even here, above the clouds,\n"
	.string "there's more for me to learn.$"
