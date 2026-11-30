@ Goldenrod City outdoor NPCs
GoldenrodCity_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_UpdateDayNightPokemon
    .byte 0

Johto_UpdateDayNightPokemon:
    gettimeofday
    goto_if_eq VAR_0x8000, TIME_NIGHT, Johto_ShowNightPokemon
    setflag FLAG_TEMP_1E
    clearflag FLAG_TEMP_1F
    end

Johto_ShowNightPokemon:
    clearflag FLAG_TEMP_1E
    setflag FLAG_TEMP_1F
    end

GoldenrodCity_EventScript_Hiker::
	lock
	faceplayer
	gettimeofday
	goto_if_eq VAR_0x8000, TIME_NIGHT, GoldenrodCity_EventScript_HikerNight
	msgbox GoldenrodCity_Text_HikerDay, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_EventScript_HikerNight:
	msgbox GoldenrodCity_Text_HikerNight, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_EventScript_Gramps::
	msgbox GoldenrodCity_Text_Gramps, MSGBOX_NPC
	end

GoldenrodCity_EventScript_Youngster2::
	msgbox GoldenrodCity_Text_Youngster2, MSGBOX_NPC
	end

GoldenrodCity_EventScript_PokefanM::
	msgbox GoldenrodCity_Text_PokefanM, MSGBOX_NPC
	end

GoldenrodCity_EventScript_Woman::
	msgbox GoldenrodCity_Text_Woman, MSGBOX_NPC
	end

GoldenrodCity_Text_HikerDay:
	.string "It was dark when I went into the\n"
	.string "GAME CORNER. Is it morning already?$"

GoldenrodCity_Text_HikerNight:
	.string "The sun was up when I went into\n"
	.string "the GAME CORNER. How is it dark?$"

GoldenrodCity_Text_Gramps:
	.string "I took a shortcut and got lost.\n"
	.string "This city is bigger than I thought!$"

GoldenrodCity_Text_Youngster2:
	.string "I got told off for playing in the\n"
	.string "DEPT. STORE basement. Oops!$"

GoldenrodCity_Text_PokefanM:
	.string "Remember the old RADIO TOWER?\n"
	.string "This one took its place.$"

GoldenrodCity_Text_Woman:
	.string "I used to train at WHITNEY's GYM.\n"
	.string "All that crying gave me headaches!$"

GoldenrodCity_EventScript_Snubbull::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SNUBBULL, CRY_MODE_NORMAL
	msgbox GoldenrodCity_Text_Snubbull, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GoldenrodCity_EventScript_Mime::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MR_MIME, CRY_MODE_NORMAL
	msgbox GoldenrodCity_Text_Mime, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GoldenrodCity_EventScript_BalloonSeller::
	lock
	faceplayer
	msgbox GoldenrodCity_Text_BalloonOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodCity_EventScript_BalloonSaleEnd
	checkmoney 100
	goto_if_eq VAR_RESULT, FALSE, GoldenrodCity_EventScript_BalloonNotEnoughMoney
	additem ITEM_AIR_BALLOON, 1
	goto_if_eq VAR_RESULT, FALSE, GoldenrodCity_EventScript_BalloonBagFull
	removemoney 100
	playse SE_SHOP
	msgbox GoldenrodCity_Text_BalloonSold, MSGBOX_DEFAULT

GoldenrodCity_EventScript_BalloonSaleEnd:
	release
	end

GoldenrodCity_EventScript_BalloonNotEnoughMoney:
	msgbox GoldenrodCity_Text_BalloonNotEnoughMoney, MSGBOX_DEFAULT
	goto GoldenrodCity_EventScript_BalloonSaleEnd

GoldenrodCity_EventScript_BalloonBagFull:
	msgbox GoldenrodCity_Text_BalloonBagFull, MSGBOX_DEFAULT
	goto GoldenrodCity_EventScript_BalloonSaleEnd

GoldenrodCity_Text_Snubbull:
	.string "SNUBBULL: Snubbull!$"

GoldenrodCity_Text_Mime:
	.string "MR. MIME: …$"

GoldenrodCity_Text_BalloonOffer:
	.string "Would you like an AIR BALLOON\nfor ¥100?$"

GoldenrodCity_Text_BalloonSold:
	.string "Thanks! Here's your AIR BALLOON.$"

GoldenrodCity_Text_BalloonNotEnoughMoney:
	.string "You don't have enough money.$"

GoldenrodCity_Text_BalloonBagFull:
	.string "There's no room in your Bag.$"
