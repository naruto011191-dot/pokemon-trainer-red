TinTower_RoofDay_MapScripts::
	.byte 0

TinTower_RoofDay_EventScript_Will::
	cleartrainerflag TRAINER_TIN_TOWER_WILL
	trainerbattle_single TRAINER_TIN_TOWER_WILL, TinTower_RoofDay_Text_WillSeen, TinTower_RoofDay_Text_WillBeaten
	msgbox TinTower_RoofDay_Text_WillAfter, MSGBOX_AUTOCLOSE
	end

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
