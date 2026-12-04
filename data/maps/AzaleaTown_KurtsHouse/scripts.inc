AzaleaTown_KurtsHouse_MapScripts::
	.byte 0

AzaleaTown_KurtsHouse_EventScript_Girl::
	msgbox AzaleaTown_KurtsHouse_Text_Girl, MSGBOX_NPC
	end

AzaleaTown_KurtsHouse_EventScript_Kurt::
	lock
	faceplayer
	checkitem ITEM_GS_BALL
	call_if_eq VAR_RESULT, TRUE, AzaleaTown_KurtsHouse_EventScript_GSBallHint
	msgbox AzaleaTown_KurtsHouse_Text_Offer, MSGBOX_DEFAULT
	closemessage
AzaleaTown_KurtsHouse_EventScript_Menu:
	multichoice 1, 0, MULTI_KURT_BALLS, FALSE
	switch VAR_RESULT
	case 0, AzaleaTown_KurtsHouse_EventScript_Love
	case 1, AzaleaTown_KurtsHouse_EventScript_Lure
	case 2, AzaleaTown_KurtsHouse_EventScript_Friend
	case 3, AzaleaTown_KurtsHouse_EventScript_Heavy
	case 4, AzaleaTown_KurtsHouse_EventScript_Moon
	case 5, AzaleaTown_KurtsHouse_EventScript_Fast
	case 6, AzaleaTown_KurtsHouse_EventScript_Level
	goto AzaleaTown_KurtsHouse_EventScript_Leave

AzaleaTown_KurtsHouse_EventScript_Love:
	setvar VAR_TEMP_0, ITEM_PECHA_BERRY
	setvar VAR_TEMP_1, ITEM_LOVE_BALL
	goto AzaleaTown_KurtsHouse_EventScript_Craft

AzaleaTown_KurtsHouse_EventScript_Lure:
	setvar VAR_TEMP_0, ITEM_RAWST_BERRY
	setvar VAR_TEMP_1, ITEM_LURE_BALL
	goto AzaleaTown_KurtsHouse_EventScript_Craft

AzaleaTown_KurtsHouse_EventScript_Friend:
	setvar VAR_TEMP_0, ITEM_CHERI_BERRY
	setvar VAR_TEMP_1, ITEM_FRIEND_BALL
	goto AzaleaTown_KurtsHouse_EventScript_Craft

AzaleaTown_KurtsHouse_EventScript_Heavy:
	setvar VAR_TEMP_0, ITEM_ORAN_BERRY
	setvar VAR_TEMP_1, ITEM_HEAVY_BALL
	goto AzaleaTown_KurtsHouse_EventScript_Craft

AzaleaTown_KurtsHouse_EventScript_Moon:
	setvar VAR_TEMP_0, ITEM_CHESTO_BERRY
	setvar VAR_TEMP_1, ITEM_MOON_BALL
	goto AzaleaTown_KurtsHouse_EventScript_Craft

AzaleaTown_KurtsHouse_EventScript_Fast:
	setvar VAR_TEMP_0, ITEM_ASPEAR_BERRY
	setvar VAR_TEMP_1, ITEM_FAST_BALL
	goto AzaleaTown_KurtsHouse_EventScript_Craft

AzaleaTown_KurtsHouse_EventScript_Level:
	setvar VAR_TEMP_0, ITEM_PERSIM_BERRY
	setvar VAR_TEMP_1, ITEM_LEVEL_BALL
AzaleaTown_KurtsHouse_EventScript_Craft:
	bufferitemnameplural STR_VAR_1, VAR_TEMP_0, 5
	checkitem VAR_TEMP_0, 5
	goto_if_eq VAR_RESULT, FALSE, AzaleaTown_KurtsHouse_EventScript_NeedBerries
	checkitemspace VAR_TEMP_1, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox AzaleaTown_KurtsHouse_Text_Start, MSGBOX_DEFAULT
	closemessage
	playse SE_BANG
	applymovement LOCALID_AZALEA_KURT, AzaleaTown_KurtsHouse_Movement_Craft
	waitmovement LOCALID_AZALEA_KURT
	playse SE_BANG
	applymovement LOCALID_AZALEA_KURT, AzaleaTown_KurtsHouse_Movement_Craft
	waitmovement LOCALID_AZALEA_KURT
	faceplayer
	giveitem VAR_TEMP_1, 5
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	removeitem VAR_TEMP_0, 5
	msgbox AzaleaTown_KurtsHouse_Text_Done, MSGBOX_DEFAULT
	goto AzaleaTown_KurtsHouse_EventScript_Leave

AzaleaTown_KurtsHouse_EventScript_NeedBerries:
	msgbox AzaleaTown_KurtsHouse_Text_NeedBerries, MSGBOX_DEFAULT
	closemessage
	goto AzaleaTown_KurtsHouse_EventScript_Menu

AzaleaTown_KurtsHouse_EventScript_Leave:
	closemessage
	turnobject LOCALID_AZALEA_KURT, DIR_NORTH
	release
	end

AzaleaTown_KurtsHouse_EventScript_GSBallHint:
	msgbox AzaleaTown_KurtsHouse_Text_GSBallHint, MSGBOX_DEFAULT
	closemessage
	return

AzaleaTown_KurtsHouse_Movement_Craft:
	face_up
	walk_in_place_fast_up
	delay_8
	walk_in_place_fast_up
	delay_8
	walk_in_place_fast_up
	step_end

AzaleaTown_KurtsHouse_Text_Girl:
	.string "Grandpa makes special BALLS by\n"
	.string "hand. I like watching him work.$"

AzaleaTown_KurtsHouse_Text_GSBallHint:
	.string "A GS BALL? Try taking it to the\n"
	.string "shrine in ILEX FOREST.\p"
	.string "The forest's guardian may know\n"
	.string "more about it than I do.$"

AzaleaTown_KurtsHouse_Text_Offer:
	.string "I make five BALLS at a time.\p"
	.string "Each recipe takes five BERRIES\n"
	.string "of the same kind. Which BALL\l"
	.string "would you like me to make?$"

AzaleaTown_KurtsHouse_Text_NeedBerries:
	.string "I'll need five {STR_VAR_1}\n"
	.string "to make that batch.$"

AzaleaTown_KurtsHouse_Text_Start:
	.string "I'll make your BALLS now.$"

AzaleaTown_KurtsHouse_Text_Done:
	.string "There you go. Come back if you\n"
	.string "want another batch.$"
