AzaleaTown_House1_MapScripts::
	.byte 0

AzaleaTown_House1_EventScript_FirefighterHelper::
	lock
	faceplayer
	goto_if_set FLAG_AZALEA_FIREFIGHTER_RECEIVED, AzaleaTown_House1_EventScript_FirefighterReceived
	goto_if_set FLAG_AZALEA_FIREFIGHTER_WATER, AzaleaTown_House1_EventScript_OfferSquirtle
	goto_if_set FLAG_AZALEA_FIREFIGHTER_STARTED, AzaleaTown_House1_EventScript_FirefighterReminder
	setflag FLAG_AZALEA_FIREFIGHTER_STARTED
	msgbox AzaleaTown_House1_Text_FirefighterStart, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_FirefighterReminder:
	msgbox AzaleaTown_House1_Text_FirefighterReminder, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_OfferSquirtle:
	msgbox AzaleaTown_House1_Text_OfferSquirtle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, AzaleaTown_House1_EventScript_SquirtleDeclined
	givemon SPECIES_SQUIRTLE_FIREFIGHTER, 10, move1=MOVE_RAIN_DANCE, shinyMode=SHINY_MODE_NEVER
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	setflag FLAG_AZALEA_FIREFIGHTER_RECEIVED
	copyvar VAR_0x8005, VAR_RESULT
	playfanfare MUS_OBTAIN_ITEM
	message AzaleaTown_House1_Text_SquirtleGift
	waitmessage
	waitfanfare
	waitbuttonpress
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_SQUIRTLE_FIREFIGHTER
	call_if_eq VAR_0x8005, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	msgbox AzaleaTown_House1_Text_SquirtleReceived, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_SquirtleDeclined:
	msgbox AzaleaTown_House1_Text_SquirtleDeclined, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_FirefighterReceived:
	msgbox AzaleaTown_House1_Text_SquirtleReceived, MSGBOX_DEFAULT
	release
	end

AzaleaTown_House1_EventScript_CharcoalMaster::
	lock
	faceplayer
	goto_if_set FLAG_AZALEA_FIREFIGHTER_CHARCOAL, AzaleaTown_House1_EventScript_CharcoalReceived
	goto_if_unset FLAG_AZALEA_FIREFIGHTER_RECEIVED, AzaleaTown_House1_EventScript_CharcoalWait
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

AzaleaTown_House1_Text_FirefighterStart:
	.string "We need water for a fire drill.\p"
	.string "Ask our helper east of SLOWPOKE\n"
	.string "WELL, then come back to the kiln.$"

AzaleaTown_House1_Text_FirefighterReminder:
	.string "Our helper is outside, just east\n"
	.string "of SLOWPOKE WELL.$"

AzaleaTown_House1_Text_OfferSquirtle:
	.string "The water is on its way. Thanks!\p"
	.string "Would you take this SQUIRTLE with\n"
	.string "a firefighter helmet with you?$"

AzaleaTown_House1_Text_SquirtleGift:
	.string "{PLAYER} received a firefighter\n"
	.string "SQUIRTLE!$"

AzaleaTown_House1_Text_SquirtleReceived:
	.string "Take good care of SQUIRTLE.\n"
	.string "The master wants to thank you, too.$"

AzaleaTown_House1_Text_SquirtleDeclined:
	.string "Come back if you change your mind.$"

AzaleaTown_House1_Text_CharcoalWait:
	.string "My helper is getting ready for\n"
	.string "a fire drill. Go talk to him.$"

AzaleaTown_House1_Text_CharcoalReward:
	.string "Thanks for helping with the drill.\p"
	.string "I made this CHARCOAL myself.\n"
	.string "I'd like you to have it.$"

AzaleaTown_House1_Text_CharcoalReceived:
	.string "Try giving that CHARCOAL to a\n"
	.string "Fire-type POKéMON to hold.$"
