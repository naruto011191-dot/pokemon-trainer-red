@ Johto V4: AzaleaTown, geografia; nessuna storia o NPC
AzaleaTown_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, AzaleaTown_InitializeLeppaTree
    .byte 0

AzaleaTown_InitializeLeppaTree:
	goto_if_set FLAG_AZALEA_LEPPA_TREE_INITIALIZED, AzaleaTown_EndTreeSetup
	setberrytree BERRY_TREE_AZALEA_LEPPA, BERRY_ID_LEPPA, BERRY_STAGE_BERRIES
	setflag FLAG_AZALEA_LEPPA_TREE_INITIALIZED
AzaleaTown_EndTreeSetup:
	end

AzaleaTown_EventScript_Lass::
	msgbox AzaleaTown_Text_Lass, MSGBOX_NPC
	end

AzaleaTown_EventScript_Slowpoke::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox AzaleaTown_Text_Slowpoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AzaleaTown_Text_Lass:
	.string "Looking for custom BALLS?\n"
	.string "KURT makes them at his house.$"

AzaleaTown_Text_Slowpoke:
	.string "SLOWPOKE: …Yawn…$"

AzaleaTown_EventScript_FirefighterWellHelper::
	msgbox AzaleaTown_Text_WellHelper, MSGBOX_NPC
	end

AzaleaTown_Text_WellHelper:
	.string "The water from this well is\n"
	.string "always cool, even in summer.$"
