AzaleaTown_House1_MapScripts::
	.byte 0

AzaleaTown_House1_EventScript_FirefighterHelper::
	lock
	faceplayer
	goto_if_set FLAG_AZALEA_SQUAD_GOGGLES_RECEIVED, AzaleaTown_House1_EventScript_SquadThanks
	goto_if_unset FLAG_AZALEA_SQUAD_QUEST_STARTED, AzaleaTown_House1_EventScript_SquadStart
	goto_if_set FLAG_SLOWPOKE_WELL_SQUAD_REUNITED, AzaleaTown_House1_EventScript_SquadReward
	msgbox AzaleaTown_House1_Text_SquadReminder, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_SquadStart:
	clearflag FLAG_SLOWPOKE_WELL_SQUAD_STARTED
	clearflag FLAG_SLOWPOKE_WELL_SQUAD_FOUND_ONE
	clearflag FLAG_SLOWPOKE_WELL_SQUAD_FOUND_TWO
	clearflag FLAG_SLOWPOKE_WELL_SQUAD_REUNITED
	setflag FLAG_AZALEA_SQUAD_QUEST_STARTED
	msgbox AzaleaTown_House1_Text_SquadStart, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_SquadReward:
	msgbox AzaleaTown_House1_Text_SquadReward, MSGBOX_DEFAULT
	giveitem ITEM_SAFETY_GOGGLES
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_AZALEA_SQUAD_GOGGLES_RECEIVED
	release
	end

AzaleaTown_House1_EventScript_SquadThanks:
	msgbox AzaleaTown_House1_Text_SquadThanks, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_CharcoalMaster::
	lock
	faceplayer
	goto_if_set FLAG_AZALEA_FIREFIGHTER_CHARCOAL, AzaleaTown_House1_EventScript_CharcoalReceived
	goto_if_unset FLAG_AZALEA_SQUAD_GOGGLES_RECEIVED, AzaleaTown_House1_EventScript_CharcoalWait
	goto_if_set FLAG_AZALEA_WELL_DELIVERY_DONE, AzaleaTown_House1_EventScript_GiveCharcoal
	setflag FLAG_AZALEA_WELL_DELIVERY_STARTED
	msgbox AzaleaTown_House1_Text_WellDelivery, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_GiveCharcoal:
	msgbox AzaleaTown_House1_Text_CharcoalReward, MSGBOX_DEFAULT
	giveitem ITEM_CHARCOAL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_AZALEA_FIREFIGHTER_CHARCOAL
	release
	end

AzaleaTown_House1_EventScript_CharcoalWait:
	msgbox AzaleaTown_House1_Text_CharcoalWait, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_CharcoalReceived:
	msgbox AzaleaTown_House1_Text_CharcoalReceived, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_Text_SquadStart:
	.string "My brother went down into\n"
	.string "SLOWPOKE WELL a while ago.\p"
	.string "Could you check on him for me?$"

AzaleaTown_House1_Text_SquadReminder:
	.string "My brother is still down in\n"
	.string "SLOWPOKE WELL.$"

AzaleaTown_House1_Text_SquadReward:
	.string "My brother told me what you did.\p"
	.string "Thanks for helping him!\n"
	.string "I want you to have these.$"

AzaleaTown_House1_Text_SquadThanks:
	.string "Thanks again for helping\n"
	.string "my brother and his SQUIRTLE!$"

AzaleaTown_House1_Text_CharcoalWait:
	.string "My helper could use a hand.\n"
	.string "Go talk to him.$"

AzaleaTown_House1_Text_WellDelivery:
	.string "Could you pass a message to the\n"
	.string "girl east of SLOWPOKE WELL?\p"
	.string "Tell her the kiln needs water.\n"
	.string "Come back when you've told her.$"

AzaleaTown_House1_Text_CharcoalReward:
	.string "Thanks for arranging the water.\p"
	.string "I made this CHARCOAL myself.\n"
	.string "I'd like you to have it.$"

AzaleaTown_House1_Text_CharcoalReceived:
	.string "Try giving that CHARCOAL to a\n"
	.string "Fire-type POKéMON to hold.$"
