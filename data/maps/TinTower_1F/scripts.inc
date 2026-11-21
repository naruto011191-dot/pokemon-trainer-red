TinTower_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TinTower_1F_SetEscapeWarp
	.byte 0

TinTower_1F_SetEscapeWarp:
	setescapewarp MAP_BELLCHIME_TRAIL, 35, 42
	end

TinTower_1F_EventScript_SageA::
	msgbox TinTower_1F_Text_SageA, MSGBOX_NPC
	end

TinTower_1F_EventScript_SageB::
	msgbox TinTower_1F_Text_SageB, MSGBOX_NPC
	end

TinTower_1F_EventScript_SageC::
	msgbox TinTower_1F_Text_SageC, MSGBOX_NPC
	end

TinTower_1F_Text_SageA:
	.string "Lightning struck the old tower.\p"
	.string "Fire swept through it until\n"
	.string "rain put out the flames.$"

TinTower_1F_Text_SageB:
	.string "Three POKéMON perished when the\n"
	.string "other tower burned down.\p"
	.string "Legend says HO-OH gave them\n"
	.string "new life as RAIKOU, ENTEI and\l"
	.string "SUICUNE.$"

TinTower_1F_Text_SageC:
	.string "Of the three, SUICUNE is said\n"
	.string "to be closest to HO-OH.\p"
	.string "Some scholars think the UNOWN\n"
	.string "share a bond with it, too.$"
