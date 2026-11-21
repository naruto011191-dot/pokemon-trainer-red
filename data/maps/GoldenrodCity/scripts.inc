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
	goto_if_unset FLAG_SYS_POKEMON_GET, GoldenrodCity_EventScript_BalloonStartJourney
	goto_if_set FLAG_GOLDENROD_BALLOON_PIKACHU_RECEIVED, GoldenrodCity_EventScript_GiveAirBalloon
	specialvar VAR_RESULT, HasBalloonPikachu
	goto_if_eq VAR_RESULT, TRUE, GoldenrodCity_EventScript_GiveAirBalloon
	msgbox GoldenrodCity_Text_BalloonOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodCity_EventScript_BalloonDecline
	givemon SPECIES_PIKACHU_BALLOONS, 15, move1=MOVE_FLY
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	setflag FLAG_GOLDENROD_BALLOON_PIKACHU_RECEIVED
	copyvar VAR_0x8005, VAR_RESULT
	playfanfare MUS_OBTAIN_ITEM
	message GoldenrodCity_Text_BalloonReceived
	waitmessage
	waitfanfare
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_PIKACHU_BALLOONS
	call_if_eq VAR_0x8005, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	msgbox GoldenrodCity_Text_BalloonAgain, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_EventScript_GiveAirBalloon:
	setflag FLAG_GOLDENROD_BALLOON_PIKACHU_RECEIVED
	msgbox GoldenrodCity_Text_AirBalloon, MSGBOX_DEFAULT
	giveitem ITEM_AIR_BALLOON
	release
	end

GoldenrodCity_EventScript_BalloonStartJourney:
	msgbox GoldenrodCity_Text_BalloonStartJourney, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_EventScript_BalloonDecline:
	msgbox GoldenrodCity_Text_BalloonDecline, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_Text_Snubbull:
	.string "SNUBBULL: Snubbull!$"

GoldenrodCity_Text_Mime:
	.string "MR. MIME: …$"

GoldenrodCity_Text_BalloonOffer:
	.string "These balloons let PIKACHU fly!\p"
	.string "Would you like one? It's free.$"

GoldenrodCity_Text_BalloonReceived:
	.string "{PLAYER} received a balloon PIKACHU!$"

GoldenrodCity_Text_BalloonAgain:
	.string "Come back anytime for an\n"
	.string "AIR BALLOON!$"

GoldenrodCity_Text_AirBalloon:
	.string "Here, have an AIR BALLOON!$"

GoldenrodCity_Text_BalloonStartJourney:
	.string "Come see me once you have your\n"
	.string "first POKéMON.$"

GoldenrodCity_Text_BalloonDecline:
	.string "Okay! The offer still stands.$"
