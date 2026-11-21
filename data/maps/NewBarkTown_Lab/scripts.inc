NewBarkTown_Lab_MapScripts::
	.byte 0

NewBarkTown_Lab_EventScript_Elm::
	lock
	faceplayer
	msgbox NewBarkTown_Lab_Text_ElmOffer, MSGBOX_DEFAULT
	setflag FLAG_ELM_OFFERED_STARTERS
	closemessage
	release
	end

NewBarkTown_Lab_EventScript_Rowlet::
	lockall
	goto_if_unset FLAG_ELM_OFFERED_STARTERS, NewBarkTown_Lab_EventScript_AskElm
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ROWLET
	givemon SPECIES_ROWLET, 5
	goto NewBarkTown_Lab_EventScript_FinishGift

NewBarkTown_Lab_EventScript_Cyndaquil::
	lockall
	goto_if_unset FLAG_ELM_OFFERED_STARTERS, NewBarkTown_Lab_EventScript_AskElm
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CYNDAQUIL
	givemon SPECIES_CYNDAQUIL, 5
	goto NewBarkTown_Lab_EventScript_FinishGift

NewBarkTown_Lab_EventScript_Oshawott::
	lockall
	goto_if_unset FLAG_ELM_OFFERED_STARTERS, NewBarkTown_Lab_EventScript_AskElm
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
