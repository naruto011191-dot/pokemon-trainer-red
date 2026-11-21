NationalPark_Normal_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, NationalPark_UpdateDayNight
	.byte 0

NationalPark_UpdateDayNight::
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, NationalPark_ShowNightPokemon
	setflag FLAG_TEMP_1E
	end

NationalPark_ShowNightPokemon:
	setflag FLAG_TEMP_1F
	end

NationalPark_Normal_EventScript_Lass::
	msgbox NationalPark_Normal_EventScript_Lass_Text, MSGBOX_NPC
	end

NationalPark_Normal_EventScript_Lass_Text:
	.string "See these stickers on my bag?\nThey show my favorite POKéMON!$"

NationalPark_Normal_EventScript_Youngster1::
	msgbox NationalPark_Normal_EventScript_Youngster1_Text, MSGBOX_NPC
	end

NationalPark_Normal_EventScript_Youngster1_Text:
	.string "I made these stickers from my\nPOKéDEX. Want to see?$"

NationalPark_Normal_EventScript_Youngster2::
	msgbox NationalPark_Normal_EventScript_Youngster2_Text, MSGBOX_NPC
	end

NationalPark_Normal_EventScript_Youngster2_Text:
	.string "The winner gets one sticker\nfrom the other player.$"

NationalPark_Normal_EventScript_Beverly::
	trainerbattle_single TRAINER_NATIONAL_PARK_BEVERLY, NationalPark_Normal_Text_BeverlySeen, NationalPark_Normal_Text_BeverlyBeaten
	msgbox NationalPark_Normal_Text_BeverlyAfter, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_Text_BeverlySeen:
	.string "Would you like to meet my darling\nSNUBBULL? Let us battle!$"

NationalPark_Normal_Text_BeverlyBeaten:
	.string "My darling tried its best!$"

NationalPark_Normal_Text_BeverlyAfter:
	.string "Your POKéMON are adorable, too.$"

NationalPark_Normal_EventScript_Jack::
	trainerbattle_single TRAINER_NATIONAL_PARK_JACK, NationalPark_Normal_Text_JackSeen, NationalPark_Normal_Text_JackBeaten
	msgbox NationalPark_Normal_Text_JackAfter, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_Text_JackSeen:
	.string "I study POKéMON every day.\nLet me show you what I learned!$"

NationalPark_Normal_Text_JackBeaten:
	.string "I need to study some more.$"

NationalPark_Normal_Text_JackAfter:
	.string "Did you know traded POKéMON\ngrow faster than most others?$"

NationalPark_Normal_EventScript_Krise::
	trainerbattle_single TRAINER_NATIONAL_PARK_KRISE, NationalPark_Normal_Text_KriseSeen, NationalPark_Normal_Text_KriseBeaten
	msgbox NationalPark_Normal_Text_KriseAfter, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_Text_KriseSeen:
	.string "Were you looking for a battle?\nAll right, let us have one!$"

NationalPark_Normal_Text_KriseBeaten:
	.string "Well, that was unexpected.$"

NationalPark_Normal_Text_KriseAfter:
	.string "You really know your POKéMON.$"

NationalPark_Normal_EventScript_William::
	trainerbattle_single TRAINER_NATIONAL_PARK_WILLIAM, NationalPark_Normal_Text_WilliamSeen, NationalPark_Normal_Text_WilliamBeaten
	msgbox NationalPark_Normal_Text_WilliamAfter, MSGBOX_AUTOCLOSE
	end

NationalPark_Normal_Text_WilliamSeen:
	.string "I am proud of my RAICHU.\nLet me show you why!$"

NationalPark_Normal_Text_WilliamBeaten:
	.string "You got past my RAICHU!$"

NationalPark_Normal_Text_WilliamAfter:
	.string "My RAICHU is still a winner to me.$"

NationalPark_Normal_EventScript_TeacherQuickclaw::
	lock
	faceplayer
	goto_if_set FLAG_GOT_NATIONAL_PARK_QUICK_CLAW, NationalPark_Normal_EventScript_ExplainQuickClaw
	msgbox NationalPark_Normal_Text_OfferQuickClaw, MSGBOX_DEFAULT
	giveitem ITEM_QUICK_CLAW
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_NATIONAL_PARK_QUICK_CLAW
NationalPark_Normal_EventScript_ExplainQuickClaw:
	msgbox NationalPark_Normal_Text_ExplainQuickClaw, MSGBOX_DEFAULT
	release
	end

NationalPark_Normal_EventScript_Teacher2::
	lock
	faceplayer
	msgbox NationalPark_Normal_Text_Heal, MSGBOX_DEFAULT
	closemessage
	call Common_EventScript_OutOfCenterPartyHeal
	release
	end

NationalPark_Normal_EventScript_Persian::
	lock
	faceplayer
	playmoncry SPECIES_PERSIAN, CRY_MODE_NORMAL
	msgbox NationalPark_Normal_Text_Persian, MSGBOX_DEFAULT
	waitmoncry
	release
	end

NationalPark_Normal_EventScript_Item_RareCandy::
	finditem ITEM_RARE_CANDY
	end

NationalPark_Normal_EventScript_Item_Soothe_Bell::
	finditem ITEM_SOOTHE_BELL
	end

NationalPark_Normal_Text_OfferQuickClaw:
	.string "You have been working hard.\n"
	.string "Here, take this QUICK CLAW.$"

NationalPark_Normal_Text_ExplainQuickClaw:
	.string "A POKéMON holding a QUICK CLAW\n"
	.string "can sometimes move first.$"

NationalPark_Normal_Text_Heal:
	.string "I take my walks away from the\n"
	.string "tall grass. So many battles!\p"
	.string "Here, let me heal your POKéMON.$"

NationalPark_Normal_Text_Persian:
	.string "PERSIAN: Mrrrow!$"
