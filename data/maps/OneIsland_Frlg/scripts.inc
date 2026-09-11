OneIsland_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OneIsland_OnFrame
	.byte 0

OneIsland_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_ONE_ISLAND
	end

OneIsland_OnFrame::
	map_script_2 VAR_MAP_SCENE_ONE_ISLAND_HARBOR, 2, OneIsland_EventScript_EnterOneIslandFirstTime
	.2byte 0

OneIsland_EventScript_EnterOneIslandFirstTime::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_PLAYER, OneIsland_Movement_PlayerExitHarbor
	waitmovement 0
	msgbox OneIsland_Text_BillLetsGoSeeCelio
	closemessage
	applymovement LOCALID_ONE_ISLAND_BILL, OneIsland_Movement_BillWalkToPokeCenter
	applymovement LOCALID_PLAYER, OneIsland_Movement_PlayerWalkToPokeCenter
	waitmovement 0
	opendoor 14, 5
	waitdooranim
	applymovement LOCALID_ONE_ISLAND_BILL, OneIsland_Movement_BillEnterPokeCenter
	applymovement LOCALID_PLAYER, OneIsland_Movement_PlayerEnterPokeCenter
	waitmovement 0
	closedoor 14, 5
	waitdooranim
	removeobject LOCALID_ONE_ISLAND_BILL
	setvar VAR_MAP_SCENE_ONE_ISLAND_HARBOR, 3
	warp MAP_ONE_ISLAND_POKEMON_CENTER_1F, 9, 9
	waitstate
	releaseall
	end

	.macro walk_to_pokecenter
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	.endm

OneIsland_Movement_PlayerWalkToPokeCenter::
	walk_up
	walk_to_pokecenter
	step_end

OneIsland_Movement_PlayerEnterPokeCenter::
	walk_up
	walk_up
	set_invisible
	step_end

OneIsland_Movement_PlayerExitHarbor::
	walk_up
	step_end

OneIsland_Movement_BillWalkToPokeCenter::
	walk_to_pokecenter
	walk_up
	step_end

OneIsland_Movement_BillEnterPokeCenter::
	walk_up
	set_invisible
	step_end

OneIsland_EventScript_OldMan::
	lock
	faceplayer
	goto_if_set FLAG_IS_CHAMPION, OneIsland_EventScript_OldManLinkHoenn
	goto_if_set FLAG_SEVII_DETOUR_FINISHED, OneIsland_EventScript_OldManLinkKanto
	msgbox OneIsland_Text_LuckyToHaveCelioHere
	release
	end

OneIsland_EventScript_OldManLinkKanto::
	msgbox OneIsland_Text_HavePCLinkageWithKanto
	release
	end

OneIsland_EventScript_OldManLinkHoenn::
	msgbox OneIsland_Text_HavePCLinkageWithHoenn
	release
	end

OneIsland_EventScript_BaldingMan::
	msgbox OneIsland_Text_IsntWarmClimateHereGreat, MSGBOX_NPC
	end

OneIsland_EventScript_IslandSign::
	msgbox OneIsland_Text_IslandSign, MSGBOX_SIGN
	end

OneIsland_EventScript_PokemonNetCenterSign::
	msgbox OneIsland_Text_PokemonNetCenterSign, MSGBOX_SIGN
	end

OneIsland_Text_BillLetsGoSeeCelio::
	.string "BILL: Here we are!\n"
	.string "This is ONE ISLAND.\p"
	.string "There are several islands around\n"
	.string "here, and this is one of them.\p"
	.string "My friend CELIO sent the boat to\n"
	.string "fetch me here.\p"
	.string "He's in charge of the island's PC\n"
	.string "network by his lonesome.\p"
	.string "…Why am I telling you this now?\n"
	.string "Let's just go see CELIO!$"

Text_WhereDoYouWantToSail::
	.string "Ahoy, there!\n"
	.string "Where do you want to sail?$"

OneIsland_Text_LuckyToHaveCelioHere::
	.string "Here we are on an island smack in\n"
	.string "the middle of nowhere.\p"
	.string "We're lucky to have an upstanding\n"
	.string "young man like CELIO here.\p"
	.string "My granddaughter was in a tizzy\n"
	.string "over CELIO's friend.\p"
	.string "Something about a famous\n"
	.string "POKéMANIAC?\p"
	.string "I'm not sure what that means, but\n"
	.string "CELIO is quite the man!$"

OneIsland_Text_HavePCLinkageWithKanto::
	.string "My granddaughter was in a tizzy\n"
	.string "over a new breakthrough.\p"
	.string "She said we now have PC linkage\n"
	.string "with people in KANTO.\p"
	.string "I'm not sure what that means, but\n"
	.string "CELIO is quite the man!$"

OneIsland_Text_HavePCLinkageWithHoenn::
	.string "My granddaughter was in a tizzy\n"
	.string "over a new breakthrough.\p"
	.string "She said we finally have PC linkage\n"
	.string "with people in HOENN.\p"
	.string "I'm not sure what that means, but\n"
	.string "CELIO is quite the man.\p"
	.string "He would make a fine husband for\n"
	.string "my granddaughter!$"

OneIsland_Text_IslandSign::
	.string "ONE ISLAND\n"
	.string "Friends Gather at Knot Island$"

OneIsland_Text_PokemonNetCenterSign::
	.string "Expanding the POKéMON World!\n"
	.string "POKéMON NET CENTER$"

@ Unused
OneIsland_Text_ReturnToCinnabar::
	.string "グレンタウンに　もどりますか？$"

OneIsland_Text_IsntWarmClimateHereGreat::
	.string "Hi, sight-seeing, are you?\n"
	.string "Isn't the warm climate here great?$"

OneIsland_EventScript_StarterGiver::
    lock
    faceplayer

    goto_if_set FLAG_GOT_ONE_ISLAND_SECOND_STARTER, OneIsland_EventScript_StarterGiverFinished
    goto_if_set FLAG_GOT_ONE_ISLAND_FIRST_STARTER, OneIsland_EventScript_StarterGiverCheckRainbowPass

    msgbox OneIsland_Text_StarterGiverOffer, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, OneIsland_EventScript_StarterGiverChooseTotodile

@ YES = Chikorita
OneIsland_EventScript_StarterGiverChooseChikorita::
    bufferspeciesname STR_VAR_1, SPECIES_CHIKORITA
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHIKORITA
    givemon SPECIES_CHIKORITA, 10
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, OneIsland_EventScript_GotChikorita
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, OneIsland_EventScript_GotChikoritaPC
    goto Common_EventScript_NoMoreRoomForPokemon
    end

OneIsland_EventScript_GotChikorita::
    setflag FLAG_GOT_ONE_ISLAND_FIRST_STARTER
    setflag FLAG_ONE_ISLAND_CHOSE_CHIKORITA
    message OneIsland_Text_StarterGiverReceived
    waitmessage
    waitfanfare
    release
    end

OneIsland_EventScript_GotChikoritaPC::
    setflag FLAG_GOT_ONE_ISLAND_FIRST_STARTER
    setflag FLAG_ONE_ISLAND_CHOSE_CHIKORITA
    message OneIsland_Text_StarterGiverReceived
    waitmessage
    waitfanfare
    call Common_EventScript_TransferredToPC
    release
    end

@ NO = Totodile
OneIsland_EventScript_StarterGiverChooseTotodile::
    bufferspeciesname STR_VAR_1, SPECIES_TOTODILE
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TOTODILE
    givemon SPECIES_TOTODILE, 10
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, OneIsland_EventScript_GotTotodile
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, OneIsland_EventScript_GotTotodilePC
    goto Common_EventScript_NoMoreRoomForPokemon
    end

OneIsland_EventScript_GotTotodile::
    setflag FLAG_GOT_ONE_ISLAND_FIRST_STARTER
    message OneIsland_Text_StarterGiverReceived
    waitmessage
    waitfanfare
    release
    end

OneIsland_EventScript_GotTotodilePC::
    setflag FLAG_GOT_ONE_ISLAND_FIRST_STARTER
    message OneIsland_Text_StarterGiverReceived
    waitmessage
    waitfanfare
    call Common_EventScript_TransferredToPC
    release
    end

@ Primo starter già ricevuto.
OneIsland_EventScript_StarterGiverCheckRainbowPass::
    goto_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5, OneIsland_EventScript_StarterGiverGiveSecond
    msgbox OneIsland_Text_StarterGiverWait, MSGBOX_DEFAULT
    release
    end

@ Rainbow Pass ottenuto: consegna automaticamente quello non scelto.
OneIsland_EventScript_StarterGiverGiveSecond::
    goto_if_set FLAG_ONE_ISLAND_CHOSE_CHIKORITA, OneIsland_EventScript_GiveTotodileSecond

@ Se CHOSE_CHIKORITA non è settata, il primo era Totodile.
OneIsland_EventScript_GiveChikoritaSecond::
    bufferspeciesname STR_VAR_1, SPECIES_CHIKORITA
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHIKORITA
    givemon SPECIES_CHIKORITA, 10
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, OneIsland_EventScript_GotSecondStarter
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, OneIsland_EventScript_GotSecondStarterPC
    goto Common_EventScript_NoMoreRoomForPokemon
    end

OneIsland_EventScript_GiveTotodileSecond::
    bufferspeciesname STR_VAR_1, SPECIES_TOTODILE
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TOTODILE
    givemon SPECIES_TOTODILE, 10
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, OneIsland_EventScript_GotSecondStarter
    goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, OneIsland_EventScript_GotSecondStarterPC
    goto Common_EventScript_NoMoreRoomForPokemon
    end

OneIsland_EventScript_GotSecondStarter::
    setflag FLAG_GOT_ONE_ISLAND_SECOND_STARTER
    message OneIsland_Text_StarterGiverSecondReceived
    waitmessage
    waitfanfare
    release
    end

OneIsland_EventScript_GotSecondStarterPC::
    setflag FLAG_GOT_ONE_ISLAND_SECOND_STARTER
    message OneIsland_Text_StarterGiverSecondReceived
    waitmessage
    waitfanfare
    call Common_EventScript_TransferredToPC
    release
    end

OneIsland_EventScript_StarterGiverFinished::
    msgbox OneIsland_Text_StarterGiverFinished, MSGBOX_DEFAULT
    release
    end


OneIsland_Text_StarterGiverOffer::
    .string "I have two very special POKéMON.\p"
    .string "Would you like CHIKORITA?\n"
    .string "If not, I'll give you TOTODILE.$"

OneIsland_Text_StarterGiverReceived::
    .string "You received {STR_VAR_1}!\p"
    .string "Take good care of it.$"

OneIsland_Text_StarterGiverWait::
    .string "Take good care of the POKéMON\n"
    .string "I entrusted to you.\p"
    .string "Maybe one day I'll be able to entrust\n"
    .string "the other one to you, too.$"

OneIsland_Text_StarterGiverSecondReceived::
    .string "Congratulations! You've proven\n"
    .string "yourself to be a fine TRAINER.\p"
    .string "Here! I'll entrust {STR_VAR_1}\n"
    .string "to you as well.$"

OneIsland_Text_StarterGiverFinished::
    .string "Now both of those POKéMON are\n"
    .string "in your care.\p"
    .string "Keep taking good care of them.$"
