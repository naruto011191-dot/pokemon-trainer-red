NewBarkTown_Lab_MapScripts::
	.byte 0

NewBarkTown_Lab_EventScript_Elm::
	lock
	faceplayer
	specialvar VAR_RESULT, GetElmJohtoBadgeCount
	call_if_ge VAR_RESULT, 2, NewBarkTown_Lab_EventScript_GrantFirstStarter
	call_if_ge VAR_RESULT, 4, NewBarkTown_Lab_EventScript_GrantSecondStarter
	call_if_ge VAR_RESULT, 6, NewBarkTown_Lab_EventScript_GrantThirdStarter
	goto_if_lt VAR_RESULT, 8, NewBarkTown_Lab_EventScript_ElmStarterStatus
	goto_if_set FLAG_ELM_REAR_LAB_OPEN, NewBarkTown_Lab_EventScript_ElmStarterStatus
	setflag FLAG_ELM_REAR_LAB_OPEN
	msgbox NewBarkTown_Lab_Text_ElmRearLabOpen, MSGBOX_DEFAULT
	specialvar VAR_RESULT, GetElmAvailableStarters
	goto_if_eq VAR_RESULT, 0, NewBarkTown_Lab_EventScript_ElmDone
	goto NewBarkTown_Lab_EventScript_ElmOffer

NewBarkTown_Lab_EventScript_GrantFirstStarter:
	setflag FLAG_ELM_STARTER_REWARD_2
	return

NewBarkTown_Lab_EventScript_GrantSecondStarter:
	setflag FLAG_ELM_STARTER_REWARD_4
	return

NewBarkTown_Lab_EventScript_GrantThirdStarter:
	setflag FLAG_ELM_STARTER_REWARD_6
	return

NewBarkTown_Lab_EventScript_ElmStarterStatus:
	specialvar VAR_RESULT, GetElmAvailableStarters
	goto_if_ne VAR_RESULT, 0, NewBarkTown_Lab_EventScript_ElmOffer
	goto_if_set FLAG_ELM_STARTER_REWARD_6, NewBarkTown_Lab_EventScript_ElmAllStartersTaken
	msgbox NewBarkTown_Lab_Text_ElmBadgeMilestones, MSGBOX_DEFAULT
	goto NewBarkTown_Lab_EventScript_ElmDone

NewBarkTown_Lab_EventScript_ElmAllStartersTaken:
	msgbox NewBarkTown_Lab_Text_ElmAllStartersTaken, MSGBOX_DEFAULT
	goto NewBarkTown_Lab_EventScript_ElmDone

NewBarkTown_Lab_EventScript_ElmOffer:
	msgbox NewBarkTown_Lab_Text_ElmOffer, MSGBOX_DEFAULT

NewBarkTown_Lab_EventScript_ElmDone:
	release
	end

NewBarkTown_Lab_EventScript_Rowlet::
	lockall
	specialvar VAR_RESULT, GetElmAvailableStarters
	goto_if_eq VAR_RESULT, 0, NewBarkTown_Lab_EventScript_AskElm
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ROWLET
	givemon SPECIES_ROWLET, 5
	goto NewBarkTown_Lab_EventScript_FinishGift

NewBarkTown_Lab_EventScript_Cyndaquil::
	lockall
	specialvar VAR_RESULT, GetElmAvailableStarters
	goto_if_eq VAR_RESULT, 0, NewBarkTown_Lab_EventScript_AskElm
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CYNDAQUIL
	givemon SPECIES_CYNDAQUIL, 5
	goto NewBarkTown_Lab_EventScript_FinishGift

NewBarkTown_Lab_EventScript_Oshawott::
	lockall
	specialvar VAR_RESULT, GetElmAvailableStarters
	goto_if_eq VAR_RESULT, 0, NewBarkTown_Lab_EventScript_AskElm
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_OSHAWOTT
	givemon SPECIES_OSHAWOTT, 5
	goto NewBarkTown_Lab_EventScript_FinishGift

NewBarkTown_Lab_EventScript_FinishGift:
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, NewBarkTown_Lab_EventScript_NoRoom
	removeobject VAR_LAST_TALKED
	bufferspeciesname STR_VAR_1, VAR_TEMP_TRANSFERRED_SPECIES
	playfanfare MUS_OBTAIN_ITEM
	message NewBarkTown_Lab_Text_ReceivedStarter
	waitmessage
	waitfanfare
	waitbuttonpress
	call_if_eq VAR_RESULT, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	closemessage
	releaseall
	end

NewBarkTown_Lab_EventScript_NoRoom:
	msgbox gText_NoMoreRoomForPokemon, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

NewBarkTown_Lab_EventScript_AskElm:
	msgbox NewBarkTown_Lab_Text_AskElm, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

NewBarkTown_Lab_EventScript_Torchic::
	lockall
	goto_if_unset FLAG_ELM_REAR_LAB_OPEN, NewBarkTown_Lab_EventScript_AskElm
	goto_if_set FLAG_GOT_TORCHIC_GIFT, NewBarkTown_Lab_EventScript_HoennGiftTaken
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TORCHIC
	givemon SPECIES_TORCHIC, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, NewBarkTown_Lab_EventScript_NoRoom
	setflag FLAG_GOT_TORCHIC_GIFT
	goto NewBarkTown_Lab_EventScript_FinishGift

NewBarkTown_Lab_EventScript_Treecko::
	lockall
	goto_if_unset FLAG_ELM_REAR_LAB_OPEN, NewBarkTown_Lab_EventScript_AskElm
	goto_if_set FLAG_GOT_TREECKO_GIFT, NewBarkTown_Lab_EventScript_HoennGiftTaken
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TREECKO
	givemon SPECIES_TREECKO, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, NewBarkTown_Lab_EventScript_NoRoom
	setflag FLAG_GOT_TREECKO_GIFT
	goto NewBarkTown_Lab_EventScript_FinishGift

NewBarkTown_Lab_EventScript_Mudkip::
	lockall
	goto_if_unset FLAG_ELM_REAR_LAB_OPEN, NewBarkTown_Lab_EventScript_AskElm
	goto_if_set FLAG_GOT_MUDKIP_GIFT, NewBarkTown_Lab_EventScript_HoennGiftTaken
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_MUDKIP
	givemon SPECIES_MUDKIP, 5
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, NewBarkTown_Lab_EventScript_NoRoom
	setflag FLAG_GOT_MUDKIP_GIFT
	goto NewBarkTown_Lab_EventScript_FinishGift

NewBarkTown_Lab_EventScript_HoennGiftTaken:
	releaseall
	end

NewBarkTown_Lab_EventScript_BoosterEnergy::
	lock
	faceplayer
	dotimebasedevents
	goto_if_set FLAG_DAILY_ELM_LAB_BOOSTER_ENERGY_SOLD, NewBarkTown_Lab_EventScript_BoosterSoldOut
	msgbox NewBarkTown_Lab_Text_BoosterOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, NewBarkTown_Lab_EventScript_BoosterEnd
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, NewBarkTown_Lab_EventScript_BoosterNoMoney
	additem ITEM_BOOSTER_ENERGY, 1
	goto_if_eq VAR_RESULT, FALSE, NewBarkTown_Lab_EventScript_BoosterBagFull
	removemoney 500
	setflag FLAG_DAILY_ELM_LAB_BOOSTER_ENERGY_SOLD
	playse SE_SHOP
	msgbox NewBarkTown_Lab_Text_BoosterSold, MSGBOX_DEFAULT

NewBarkTown_Lab_EventScript_BoosterEnd:
	release
	end

NewBarkTown_Lab_EventScript_BoosterSoldOut:
	msgbox NewBarkTown_Lab_Text_BoosterSoldOut, MSGBOX_DEFAULT
	goto NewBarkTown_Lab_EventScript_BoosterEnd

NewBarkTown_Lab_EventScript_BoosterNoMoney:
	msgbox NewBarkTown_Lab_Text_BoosterNoMoney, MSGBOX_DEFAULT
	goto NewBarkTown_Lab_EventScript_BoosterEnd

NewBarkTown_Lab_EventScript_BoosterBagFull:
	msgbox NewBarkTown_Lab_Text_BoosterBagFull, MSGBOX_DEFAULT
	goto NewBarkTown_Lab_EventScript_BoosterEnd

NewBarkTown_Lab_EventScript_Birch::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MYSTIC_TICKET, NewBarkTown_Lab_EventScript_BirchAfterTicket
	checkitem ITEM_SILVER_FEATHER
	goto_if_eq VAR_RESULT, FALSE, NewBarkTown_Lab_EventScript_BirchMissingFeathers
	checkitem ITEM_RAINBOW_FEATHER
	goto_if_eq VAR_RESULT, FALSE, NewBarkTown_Lab_EventScript_BirchMissingFeathers
	removeitem ITEM_SILVER_FEATHER
	removeitem ITEM_RAINBOW_FEATHER
	checkitem ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, TRUE, NewBarkTown_Lab_EventScript_BirchEnableNavelRock
	additem ITEM_MYSTIC_TICKET
	goto_if_eq VAR_RESULT, FALSE, NewBarkTown_Lab_EventScript_BirchReturnFeathers
	msgbox NewBarkTown_Lab_Text_BirchFoundNavelRock
	msgreceiveditem NewBarkTown_Lab_Text_BirchReceivedMysticTicket, ITEM_MYSTIC_TICKET, 1, MUS_RG_OBTAIN_KEY_ITEM
	goto NewBarkTown_Lab_EventScript_BirchEnableNavelRock

NewBarkTown_Lab_EventScript_BirchEnableNavelRock:
	setflag FLAG_ENABLE_SHIP_NAVEL_ROCK
	setflag FLAG_RECEIVED_MYSTIC_TICKET
	goto NewBarkTown_Lab_EventScript_BirchAfterTicket

NewBarkTown_Lab_EventScript_BirchReturnFeathers:
	additem ITEM_SILVER_FEATHER
	additem ITEM_RAINBOW_FEATHER
	goto EventScript_BagIsFull

NewBarkTown_Lab_EventScript_BirchMissingFeathers:
	msgbox NewBarkTown_Lab_Text_BirchMissingFeathers
	release
	end

NewBarkTown_Lab_EventScript_BirchAfterTicket:
	msgbox NewBarkTown_Lab_Text_BirchAfterTicket
	release
	end

NewBarkTown_Lab_Text_BirchMissingFeathers:
	.string "BIRCH: Lugia and Ho-Oh have\n"
	.string "disappeared!\p"
	.string "I'd look for clues where they\n"
	.string "used to roost.\p"
	.string "Try the WHIRL ISLANDS for Lugia\n"
	.string "and the BELL TOWER for Ho-Oh.\p"
	.string "Bring me anything they left behind.$"

NewBarkTown_Lab_Text_BirchFoundNavelRock:
	.string "A SILVER FEATHER and a\n"
	.string "RAINBOW FEATHER!\p"
	.string "I found another place near the\n"
	.string "SEVII ISLANDS where they often rest.\p"
	.string "It's called NAVEL ROCK. This\n"
	.string "ticket will get you there.$"

NewBarkTown_Lab_Text_BirchReceivedMysticTicket:
	.string "{PLAYER} received the MYSTIC TICKET!$"

NewBarkTown_Lab_Text_BirchAfterTicket:
	.string "Show your MYSTIC TICKET at the\n"
	.string "VERMILION CITY harbor.\p"
	.string "The ferry can take you to NAVEL\n"
	.string "ROCK. See what you find there!$"
