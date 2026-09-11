ThreeIsland_Port_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_Port_OnTransition
	.byte 0

ThreeIsland_Port_OnTransition::
	clearflag FLAG_SYS_PC_STORAGE_DISABLED
	setflag FLAG_SEVII_DETOUR_FINISHED
	end

ThreeIsland_Port_EventScript_Woman::
	lock
	faceplayer
	goto_if_ge VAR_MAP_SCENE_TWO_ISLAND_JOYFUL_GAME_CORNER, 2, ThreeIsland_Port_EventScript_WomanLostelleFound
	goto_if_ge VAR_MAP_SCENE_THREE_ISLAND, 4, ThreeIsland_Port_EventScript_WomanBikersGone
	msgbox ThreeIsland_Port_Text_IllCallThePolice
	release
	end

ThreeIsland_Port_EventScript_WomanLostelleFound::
	msgbox ThreeIsland_Port_Text_EverythingTurnedOutForBest
	release
	end

ThreeIsland_Port_EventScript_WomanBikersGone::
	msgbox ThreeIsland_Port_Text_ThankGoodnessBikersGone
	release
	end

ThreeIsland_Port_EventScript_Biker1::
	msgbox ThreeIsland_Port_Text_WereKantoRiderFederation, MSGBOX_NPC
	end

ThreeIsland_Port_EventScript_Biker2::
	lock
	msgbox ThreeIsland_Port_Text_ForkOverMoney
	release
	end

ThreeIsland_Port_Text_WereKantoRiderFederation::
	.string "We're the KANTO RIDER FEDERATION!\n"
	.string "Vroom! Vavavavooom! Vroom!\p"
	.string "My bike's wimpy, so I have to\n"
	.string "make exhaust noises myself!$"

ThreeIsland_Port_Text_ForkOverMoney::
	.string "Hey, hey, lady!\n"
	.string "Fork over some spending money!$"

ThreeIsland_Port_Text_IllCallThePolice::
	.string "Aiyeeh!\p"
	.string "Wh-who are you?!\n"
	.string "I… I'll call the police!$"

ThreeIsland_Port_Text_ThankGoodnessBikersGone::
	.string "Those BIKERS…\n"
	.string "Are they gone?\p"
	.string "Oh, thank goodness!\n"
	.string "They certainly had me terrified!$"

ThreeIsland_Port_Text_EverythingTurnedOutForBest::
	.string "Those BIKERS ran off, and\n"
	.string "LOSTELLE was found safe.\p"
	.string "Everything turned out for the best!$"

ThreeIsland_Port_EventScript_StarterGiver::
    lock
    faceplayer

    goto_if_set FLAG_GOT_THREE_ISLAND_SECOND_STARTER, ThreeIsland_Port_EventScript_StarterGiverFinished
    goto_if_set FLAG_GOT_THREE_ISLAND_FIRST_STARTER, ThreeIsland_Port_EventScript_StarterGiverCheckRainbowPass

    msgbox ThreeIsland_Port_Text_StarterGiverOffer, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, ThreeIsland_Port_EventScript_StarterGiverChooseLitten

@ YES = Popplio
ThreeIsland_Port_EventScript_StarterGiverChoosePopplio::
    bufferspeciesname STR_VAR_1, SPECIES_POPPLIO
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_POPPLIO
    givemon SPECIES_POPPLIO, 10
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, ThreeIsland_Port_EventScript_GotPopplio
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, ThreeIsland_Port_EventScript_GotPopplioPC
    goto Common_EventScript_NoMoreRoomForPokemon
    end

ThreeIsland_Port_EventScript_GotPopplio::
    setflag FLAG_GOT_THREE_ISLAND_FIRST_STARTER
    setflag FLAG_THREE_ISLAND_CHOSE_POPPLIO
    message ThreeIsland_Port_Text_StarterGiverReceived
    waitmessage
    waitfanfare
    release
    end

ThreeIsland_Port_EventScript_GotPopplioPC::
    setflag FLAG_GOT_THREE_ISLAND_FIRST_STARTER
    setflag FLAG_THREE_ISLAND_CHOSE_POPPLIO
    message ThreeIsland_Port_Text_StarterGiverReceived
    waitmessage
    waitfanfare
    call Common_EventScript_TransferredToPC
    release
    end

@ NO = Litten
ThreeIsland_Port_EventScript_StarterGiverChooseLitten::
    bufferspeciesname STR_VAR_1, SPECIES_LITTEN
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LITTEN
    givemon SPECIES_LITTEN, 10
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, ThreeIsland_Port_EventScript_GotLitten
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, ThreeIsland_Port_EventScript_GotLittenPC
    goto Common_EventScript_NoMoreRoomForPokemon
    end

ThreeIsland_Port_EventScript_GotLitten::
    setflag FLAG_GOT_THREE_ISLAND_FIRST_STARTER
    message ThreeIsland_Port_Text_StarterGiverReceived
    waitmessage
    waitfanfare
    release
    end

ThreeIsland_Port_EventScript_GotLittenPC::
    setflag FLAG_GOT_THREE_ISLAND_FIRST_STARTER
    message ThreeIsland_Port_Text_StarterGiverReceived
    waitmessage
    waitfanfare
    call Common_EventScript_TransferredToPC
    release
    end

ThreeIsland_Port_EventScript_StarterGiverCheckRainbowPass::
    goto_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5, ThreeIsland_Port_EventScript_StarterGiverGiveSecond
    msgbox ThreeIsland_Port_Text_StarterGiverWait, MSGBOX_DEFAULT
    release
    end

ThreeIsland_Port_EventScript_StarterGiverGiveSecond::
    goto_if_set FLAG_THREE_ISLAND_CHOSE_POPPLIO, ThreeIsland_Port_EventScript_GiveLittenSecond

@ If CHOSE_POPPLIO is not set, the first starter was Litten.
ThreeIsland_Port_EventScript_GivePopplioSecond::
    bufferspeciesname STR_VAR_1, SPECIES_POPPLIO
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_POPPLIO
    givemon SPECIES_POPPLIO, 10
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, ThreeIsland_Port_EventScript_GotSecondStarter
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, ThreeIsland_Port_EventScript_GotSecondStarterPC
    goto Common_EventScript_NoMoreRoomForPokemon
    end

ThreeIsland_Port_EventScript_GiveLittenSecond::
    bufferspeciesname STR_VAR_1, SPECIES_LITTEN
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LITTEN
    givemon SPECIES_LITTEN, 10
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, ThreeIsland_Port_EventScript_GotSecondStarter
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, ThreeIsland_Port_EventScript_GotSecondStarterPC
    goto Common_EventScript_NoMoreRoomForPokemon
    end

ThreeIsland_Port_EventScript_GotSecondStarter::
    setflag FLAG_GOT_THREE_ISLAND_SECOND_STARTER
    message ThreeIsland_Port_Text_StarterGiverSecondReceived
    waitmessage
    waitfanfare
    release
    end

ThreeIsland_Port_EventScript_GotSecondStarterPC::
    setflag FLAG_GOT_THREE_ISLAND_SECOND_STARTER
    message ThreeIsland_Port_Text_StarterGiverSecondReceived
    waitmessage
    waitfanfare
    call Common_EventScript_TransferredToPC
    release
    end

ThreeIsland_Port_EventScript_StarterGiverFinished::
    msgbox ThreeIsland_Port_Text_StarterGiverFinished, MSGBOX_DEFAULT
    release
    end


ThreeIsland_Port_Text_StarterGiverOffer::
    .string "I have two very special POKéMON.\p"
    .string "Would you like POPPLIO?\n"
    .string "If not, I'll give you LITTEN.$"

ThreeIsland_Port_Text_StarterGiverReceived::
    .string "You received {STR_VAR_1}!\p"
    .string "Take good care of it.$"

ThreeIsland_Port_Text_StarterGiverWait::
    .string "Take good care of the POKéMON\n"
    .string "I entrusted to you.\p"
    .string "Maybe one day I'll be able to entrust\n"
    .string "the other one to you, too.$"

ThreeIsland_Port_Text_StarterGiverSecondReceived::
    .string "Congratulations! You've proven\n"
    .string "yourself to be a fine TRAINER.\p"
    .string "Here! I'll entrust {STR_VAR_1}\n"
    .string "to you as well.$"

ThreeIsland_Port_Text_StarterGiverFinished::
    .string "Now both of those POKéMON are\n"
    .string "in your care.\p"
    .string "Keep taking good care of them.$"


ThreeIsland_Port_EventScript_ArmorFossil::
     giveitem ITEM_ARMOR_FOSSIL
     goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
     setflag FLAG_GOT_ARMOR_FOSSIL_THREE_ISLAND
     closemessage
     removeobject LOCALID_ARMOR_FOSSIL
     end

ThreeIsland_Port_EventScript_SkullFossil::
     giveitem ITEM_SKULL_FOSSIL
     goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
     setflag FLAG_GOT_SKULL_FOSSIL_THREE_ISLAND
     closemessage
     removeobject LOCALID_SKULL_FOSSIL
     end

