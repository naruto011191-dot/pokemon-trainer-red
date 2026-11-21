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
	lock
	faceplayer
	goto_if_set FLAG_AZALEA_FIREFIGHTER_WATER, AzaleaTown_EventScript_FirefighterWaterReady
	goto_if_unset FLAG_AZALEA_FIREFIGHTER_STARTED, AzaleaTown_EventScript_FirefighterWellIdle
	setflag FLAG_AZALEA_FIREFIGHTER_WATER
	msgbox AzaleaTown_Text_FirefighterWaterSent, MSGBOX_DEFAULT
	release
	end

AzaleaTown_EventScript_FirefighterWaterReady:
	msgbox AzaleaTown_Text_FirefighterWaterReady, MSGBOX_DEFAULT
	release
	end

AzaleaTown_EventScript_FirefighterWellIdle:
	msgbox AzaleaTown_Text_FirefighterWellIdle, MSGBOX_DEFAULT
	release
	end

AzaleaTown_Text_FirefighterWaterSent:
	.string "You need water for the fire drill?\n"
	.string "I'll send it to the kiln now.\p"
	.string "Tell the helper it's on its way.$"

AzaleaTown_Text_FirefighterWaterReady:
	.string "I sent the water to the kiln.$"

AzaleaTown_Text_FirefighterWellIdle:
	.string "I supply water for the fire drills\n"
	.string "at the CHARCOAL KILN.$"
