BirthIsland_Harbor_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BirthIsland_Harbor_Frlg_PrepareRogueCelio
	.byte 0

BirthIsland_Harbor_EventScript_Sailor_Frlg::
	lock
	faceplayer
	message Text_WhereDoYouWantToSail
	waitmessage
	setvar VAR_0x8004, SEAGALLOP_BIRTH_ISLAND
	multichoice 20, 8, MULTI_SEAGALLOP_VERMILION, FALSE
	switch VAR_RESULT
	case 0, EventScript_SailToVermilionCity
	case 1, EventScript_CancelSail
	case 127, EventScript_CancelSail
	end

BirthIsland_Harbor_Frlg_PrepareRogueCelio:
	special BirthRogue_PrepareMap
	end

BirthIsland_Harbor_EventScript_RogueCelio::
	lock
	faceplayer
	special BirthRogue_TryUnlock
	goto_if_eq VAR_RESULT, TRUE, BirthIsland_Harbor_EventScript_RogueIntro
	specialvar VAR_RESULT, BirthRogue_GetRewardPending
	goto_if_eq VAR_RESULT, TRUE, BirthIsland_Harbor_EventScript_RogueReward
	specialvar VAR_RESULT, BirthRogue_GetActiveSpecies
	goto_if_eq VAR_RESULT, SPECIES_NONE, BirthIsland_Harbor_EventScript_RogueDoneToday
	bufferspeciesname STR_VAR_1, VAR_RESULT
	msgbox BirthIsland_Harbor_Text_RogueActive
	release
	end

BirthIsland_Harbor_EventScript_RogueIntro:
	msgbox BirthIsland_Harbor_Text_RogueIntro
	release
	end

BirthIsland_Harbor_EventScript_RogueDoneToday:
	msgbox BirthIsland_Harbor_Text_RogueDoneToday
	release
	end

BirthIsland_Harbor_EventScript_RogueReward:
	message BirthIsland_Harbor_Text_RogueReward
	waitmessage
	multichoice 0, 0, MULTI_BIRTH_ROGUE_REWARD, FALSE
	switch VAR_RESULT
	case 0, BirthIsland_Harbor_EventScript_RogueCapsule
	case 1, BirthIsland_Harbor_EventScript_RoguePatch
	release
	end

BirthIsland_Harbor_EventScript_RogueCapsule:
	setvar VAR_0x8004, ITEM_ABILITY_CAPSULE
	goto BirthIsland_Harbor_EventScript_GiveRogueReward

BirthIsland_Harbor_EventScript_RoguePatch:
	setvar VAR_0x8004, ITEM_ABILITY_PATCH
	goto BirthIsland_Harbor_EventScript_GiveRogueReward

BirthIsland_Harbor_EventScript_GiveRogueReward:
	giveitem VAR_0x8004
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	special BirthRogue_RecordRewardClaim
	release
	end

BirthIsland_Harbor_Text_RogueIntro:
	.string "I'm picking up traces of a strange\n"
	.string "energy. DEOXYS may have left it\l"
	.string "behind.\p"
	.string "It's drawing POKéMON here and\n"
	.string "making them Mega Evolve on their\l"
	.string "own, just like MEGA RAYQUAZA.\p"
	.string "Could you battle these POKéMON?\n"
	.string "It would help my research. One\l"
	.string "has already appeared outside.$"

BirthIsland_Harbor_Text_RogueActive:
	.string "I detected a {STR_VAR_1} outside.\p"
	.string "Come see me after the battle.$"

BirthIsland_Harbor_Text_RogueDoneToday:
	.string "The island is quiet for now.\n"
	.string "Check back on another day.$"

BirthIsland_Harbor_Text_RogueReward:
	.string "Thanks for your help!\n"
	.string "Which reward would you like?$"
