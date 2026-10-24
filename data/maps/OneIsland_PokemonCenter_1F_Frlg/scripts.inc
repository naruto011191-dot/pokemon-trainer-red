OneIsland_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	map_script MAP_SCRIPT_ON_LOAD, OneIsland_PokemonCenter_1F_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OneIsland_PokemonCenter_1F_OnFrame
	.byte 0

OneIsland_PokemonCenter_1F_OnLoad::
	call_if_ge VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5, OneIsland_PokemonCenter_1F_EventScript_SetRubyMetatile
	call_if_set FLAG_IS_CHAMPION, OneIsland_PokemonCenter_1F_EventScript_SetNetworkMachineOn
	end

OneIsland_PokemonCenter_1F_EventScript_SetRubyMetatile::
	setmetatile 13, 4, METATILE_PokemonCenterFrlg_NetworkMachine_Ruby, 1
	return

OneIsland_PokemonCenter_1F_EventScript_SetSapphireMetatile::
	setmetatile 16, 4, METATILE_PokemonCenterFrlg_NetworkMachine_Sapphire, 1
	return

OneIsland_PokemonCenter_1F_EventScript_SetNetworkMachineOn::
	call OneIsland_PokemonCenter_1F_EventScript_SetSapphireMetatile
	setmetatile 14, 4, METATILE_PokemonCenterFrlg_NetworkMachine_ScreenLeft_On, 1
	setmetatile 15, 4, METATILE_PokemonCenterFrlg_NetworkMachine_ScreenRight_On, 1
	return

OneIsland_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_ONE_ISLAND
	call_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 6, OneIsland_PokemonCenter_1F_EventScript_SetCelioQuestDone
	call_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 0, OneIsland_PokemonCenter_1F_EventScript_SetBillCelioFirstMeetingPos
	call_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 2, OneIsland_PokemonCenter_1F_EventScript_SetBillCelioReadyToLeavePos
	end

OneIsland_PokemonCenter_1F_EventScript_SetCelioQuestDone::
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 7
	return

OneIsland_PokemonCenter_1F_EventScript_SetBillCelioFirstMeetingPos::
	setobjectxyperm LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, 9, 8
	setobjectmovementtype LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, MOVEMENT_TYPE_FACE_UP
	setobjectxyperm LOCALID_CELIO, 15, 6
	setobjectmovementtype LOCALID_CELIO, MOVEMENT_TYPE_FACE_UP
	return

OneIsland_PokemonCenter_1F_EventScript_SetBillCelioReadyToLeavePos::
	setobjectxyperm LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, 14, 7
	setobjectmovementtype LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, MOVEMENT_TYPE_FACE_LEFT
	setobjectxyperm LOCALID_CELIO, 14, 8
	setobjectmovementtype LOCALID_CELIO, MOVEMENT_TYPE_FACE_LEFT
	return

OneIsland_PokemonCenter_1F_OnFrame::
	map_script_2 VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 0, OneIsland_PokemonCenter_1F_EventScript_MeetCelioScene
	.2byte 0

OneIsland_PokemonCenter_1F_EventScript_MeetCelioScene::
	lockall
	textcolor NPC_TEXT_COLOR_MALE
	applymovement LOCALID_PLAYER, OneIsland_PokemonCenter_1F_Movement_PlayerWalkToCelio
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, OneIsland_PokemonCenter_1F_Movement_BillWalkToCelio
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_BillHeyThereCelio
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_CELIO, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_CELIO, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_CELIO, Common_Movement_Delay48
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_CelioCantBelieveYouCameOut
	msgbox OneIsland_PokemonCenter_1F_Text_BillHowsYourResearchComing
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_ThisIsMyBuddyCelio
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	call_if_set FLAG_SYS_GAME_CLEAR, OneIsland_PokemonCenter_1F_EventScript_IntroducePlayerChamp
	call_if_unset FLAG_SYS_GAME_CLEAR, OneIsland_PokemonCenter_1F_EventScript_IntroducePlayerNotChamp
	applymovement LOCALID_CELIO, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_CelioThatsReallyImpressive
	msgbox OneIsland_PokemonCenter_1F_Text_BillBringMeUpToSpeed
	applymovement LOCALID_CELIO, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_CelioPCsCantLinkWithYours
	closemessage
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_BillLetMeHelpYou
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_CanYouDeliverThisMeteoritePlayer
	msgreceiveditem OneIsland_PokemonCenter_1F_Text_AcceptedMeteoriteFromBill, ITEM_METEORITE, 1, MUS_RG_OBTAIN_KEY_ITEM
	additem ITEM_METEORITE
	applymovement LOCALID_CELIO, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_CelioPleaseTakeThis
	giveitem_msg OneIsland_PokemonCenter_1F_Text_ObtainedTriPass, ITEM_TRI_PASS, 1, MUS_RG_OBTAIN_KEY_ITEM
	msgbox OneIsland_PokemonCenter_1F_Text_PassLetsYouTravelBetweenIslands
	call_if_ge VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 2, OneIsland_PokemonCenter_1F_EventScript_ReceiveTownMapPage
	call_if_lt VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 2, OneIsland_PokemonCenter_1F_EventScript_ReceiveTownMap
	setflag FLAG_SYS_SEVII_MAP_123
	msgbox OneIsland_PokemonCenter_1F_Text_BillCatchYouLater
	closemessage
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	applymovement LOCALID_CELIO, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	setflag FLAG_SYS_PC_STORAGE_DISABLED
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 1
	releaseall
	end

OneIsland_PokemonCenter_1F_EventScript_IntroducePlayerChamp::
	msgbox OneIsland_PokemonCenter_1F_Text_PlayerIsReigningPokemonChamp
	return

OneIsland_PokemonCenter_1F_EventScript_IntroducePlayerNotChamp::
	msgbox OneIsland_PokemonCenter_1F_Text_PlayerIsRisingPokemonChamp
	return

OneIsland_PokemonCenter_1F_EventScript_ReceiveTownMapPage::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message OneIsland_PokemonCenter_1F_Text_ReceivedExtraPageForTownMap
	waitmessage
	waitfanfare
	call EventScript_RestorePrevTextColor
	return

OneIsland_PokemonCenter_1F_EventScript_ReceiveTownMap::
	setflag FLAG_HIDE_TOWN_MAP
	setvar VAR_MAP_SCENE_PALLET_TOWN_RIVALS_HOUSE, 2
	giveitem_msg OneIsland_PokemonCenter_1F_Text_ReceivedTownMap, ITEM_TOWN_MAP, 1, MUS_RG_OBTAIN_KEY_ITEM
	return

OneIsland_PokemonCenter_1F_Movement_PlayerWalkToCelio::
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

OneIsland_PokemonCenter_1F_Movement_BillWalkToCelio::
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_in_place_faster_right
	step_end

@ Unused
OneIsland_PokemonCenter_1F_Movement_WalkUp:
	walk_up
	step_end

@ Unused
OneIsland_PokemonCenter_1F_Movement_StepAsideLeft::
	walk_left
	walk_in_place_faster_right
	step_end

OneIsland_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

OneIsland_PokemonCenter_1F_EventScript_Bill::
	lock
	goto_if_set FLAG_SEVII_DETOUR_FINISHED, OneIsland_PokemonCenter_1F_EventScript_BillGoTakeStroll
	msgbox OneIsland_PokemonCenter_1F_Text_HmmHowAboutLikeThis
	release
	end

OneIsland_PokemonCenter_1F_EventScript_BillGoTakeStroll::
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_FacePlayer
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_GotPCWorkingStrollAWhileMore
	release
	end

OneIsland_PokemonCenter_1F_EventScript_Celio::
    lock
    faceplayer
    goto_if_unset FLAG_DEFEATED_GIOVANNI_ISLE_CLEAR, OneIsland_PokemonCenter_1F_EventScript_CelioVanilla
    goto_if_unset FLAG_SEEN_TURO_PPP_INTRO, OneIsland_PokemonCenter_1F_EventScript_CelioVanilla
    goto_if_set FLAG_DEFEATED_NECROZMA_DAWN, OneIsland_PokemonCenter_1F_EventScript_CelioPostNecrozma
    goto_if_set FLAG_DEFEATED_BLUE_VIRIDIAN_LORE, OneIsland_PokemonCenter_1F_EventScript_CelioThreeIslandReminder
    goto_if_set FLAG_CELIO_SENT_TO_BLUE, OneIsland_PokemonCenter_1F_EventScript_CelioBlueReminder
    goto_if_set FLAG_DEFEATED_RAINBOW_CAVE_DUO, OneIsland_PokemonCenter_1F_EventScript_CelioOakMissing
    goto_if_set FLAG_SENT_TO_ALTERING_CAVE_BY_CELIO, OneIsland_PokemonCenter_1F_EventScript_CelioAlteringCaveReminder
    goto OneIsland_PokemonCenter_1F_EventScript_CelioTypeNull

OneIsland_PokemonCenter_1F_EventScript_CelioPostNecrozma::
    goto_if_set FLAG_GOT_N_SOLARIZER_FROM_CELIO, OneIsland_PokemonCenter_1F_EventScript_CelioPostNecrozmaDone
    msgbox OneIsland_PokemonCenter_1F_Text_CelioPostNecrozmaCongratulations
    giveitem_msg OneIsland_PokemonCenter_1F_Text_ReceivedNSolarizerFromCelio, ITEM_N_SOLARIZER, 1, MUS_RG_OBTAIN_KEY_ITEM
    setflag FLAG_GOT_N_SOLARIZER_FROM_CELIO
    msgbox OneIsland_PokemonCenter_1F_Text_CelioPostNecrozmaSolarizer
    release
    end

OneIsland_PokemonCenter_1F_EventScript_CelioPostNecrozmaDone::
    msgbox OneIsland_PokemonCenter_1F_Text_CelioPostNecrozmaDone
    release
    end

OneIsland_PokemonCenter_1F_EventScript_CelioVanilla::
	goto_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 7, OneIsland_PokemonCenter_1F_EventScript_CelioGiveBillFact
	goto_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 6, OneIsland_PokemonCenter_1F_EventScript_CelioJustGivenSapphire
	goto_if_set FLAG_RECOVERED_SAPPHIRE, OneIsland_PokemonCenter_1F_EventScript_GiveCelioSapphire
	goto_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5, OneIsland_PokemonCenter_1F_EventScript_ExplainRainbowPass
	goto_if_set FLAG_GOT_RUBY, OneIsland_PokemonCenter_1F_EventScript_GiveCelioRuby
	goto_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 4, OneIsland_PokemonCenter_1F_EventScript_CelioWaitingForRuby
	specialvar VAR_RESULT, IsNationalPokedexEnabled
	goto_if_eq VAR_RESULT, TRUE, OneIsland_PokemonCenter_1F_EventScript_CelioRequestRuby
	goto_if_eq VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 3, OneIsland_PokemonCenter_1F_EventScript_CelioPlayerMissingNationalDex
	msgbox OneIsland_PokemonCenter_1F_Text_SorryForBeingPoorHost
	closemessage
	applymovement LOCALID_CELIO, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

OneIsland_PokemonCenter_1F_EventScript_CelioTypeNull::
      msgbox OneIsland_PokemonCenter_1F_Text_CelioWhatHappened
      givemon SPECIES_TYPE_NULL, 50
      setflag FLAG_GOT_TYPE_NULL_FROM_CELIO
      msgbox OneIsland_PokemonCenter_1F_Text_CelioReturnToAlteringCave
      setflag FLAG_SENT_TO_ALTERING_CAVE_BY_CELIO
      release
      end

OneIsland_PokemonCenter_1F_EventScript_CelioOakMissing::
    msgbox OneIsland_PokemonCenter_1F_Text_CelioOakMissing
    setflag FLAG_CELIO_SENT_TO_BLUE
    release
    end

OneIsland_PokemonCenter_1F_EventScript_CelioBlueReminder::
    msgbox OneIsland_PokemonCenter_1F_Text_CelioBlueReminder
    release
    end

OneIsland_PokemonCenter_1F_EventScript_CelioThreeIslandReminder::
    msgbox OneIsland_PokemonCenter_1F_Text_CelioThreeIslandReminder
    release
    end

OneIsland_PokemonCenter_1F_EventScript_CelioAlteringCaveReminder::
      msgbox OneIsland_PokemonCenter_1F_Text_CelioAlteringCaveReminder
      release
      end

OneIsland_PokemonCenter_1F_EventScript_CelioGiveBillFact::
	msgbox OneIsland_PokemonCenter_1F_Text_CelioHearingRumorsAboutYou
	random 3
	goto_if_eq VAR_RESULT, 0, OneIsland_PokemonCenter_1F_EventScript_BillFact1
	goto_if_eq VAR_RESULT, 1, OneIsland_PokemonCenter_1F_EventScript_BillFact2
	famechecker FAMECHECKER_BILL, 5
	msgbox OneIsland_PokemonCenter_1F_Text_BillCantStomachMilk
	release
	end

OneIsland_PokemonCenter_1F_EventScript_BillFact1::
	famechecker FAMECHECKER_BILL, 3
	msgbox OneIsland_PokemonCenter_1F_Text_BillsFirstMonWasAbra
	release
	end

OneIsland_PokemonCenter_1F_EventScript_BillFact2::
	famechecker FAMECHECKER_BILL, 4
	msgbox OneIsland_PokemonCenter_1F_Text_BillsHometownInGoldenrod
	release
	end

OneIsland_PokemonCenter_1F_EventScript_CelioJustGivenSapphire::
	msgbox OneIsland_PokemonCenter_1F_Text_WishYouBestOfLuck
	release
	end

OneIsland_PokemonCenter_1F_EventScript_GiveCelioSapphire::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_OBTAIN_TMHM
	message OneIsland_PokemonCenter_1F_Text_HandedSapphireToCelio
	waitmessage
	waitfanfare
	call EventScript_RestorePrevTextColor
	removeitem ITEM_SAPPHIRE
	msgbox OneIsland_PokemonCenter_1F_Text_ThankYouGiveMeTime
	closemessage
	applymovement LOCALID_CELIO, OneIsland_PokemonCenter_1F_Movement_CelioPutGemInMachine
	waitmovement 0
	playse SE_CLICK
	call OneIsland_PokemonCenter_1F_EventScript_SetSapphireMetatile
	special DrawWholeMapView
	msgbox OneIsland_PokemonCenter_1F_Text_OkayThisIsGood
	closemessage
	delay 60
	applymovement LOCALID_CELIO, OneIsland_PokemonCenter_1F_Movement_CelioCheckMachine
	waitmovement 0
	delay 30
	applymovement LOCALID_CELIO, OneIsland_PokemonCenter_1F_Movement_CelioCheckMachine
	waitmovement 0
	delay 40
	playse SE_PC_ON
	call OneIsland_PokemonCenter_1F_EventScript_SetNetworkMachineOn
	special DrawWholeMapView
	msgbox OneIsland_PokemonCenter_1F_Text_LinkedUpWithLanette
	applymovement LOCALID_CELIO, Common_Movement_FacePlayer
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_ManagedToLinkWithHoennThankYou
	special SetPostgameFlags
	setflag FLAG_UNLOCKED_PATTERN_BUSH_CELEBI
	setflag FLAG_UNLOCKED_WEATHER_TRIO
	setflag FLAG_IS_CHAMPION
	setflag FLAG_HIDE_CERULEAN_CAVE_GUARD
	setflag FLAG_HIDE_LORELEI_IN_HER_HOUSE
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 6
	special InitRoamer
	release
	end

OneIsland_PokemonCenter_1F_EventScript_ExplainRainbowPass::
	msgbox OneIsland_PokemonCenter_1F_Text_PassLetYouGetToAllIslands
	release
	end

OneIsland_PokemonCenter_1F_EventScript_GiveCelioRuby::
	msgbox OneIsland_PokemonCenter_1F_Text_OhThats
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_OBTAIN_TMHM
	message OneIsland_PokemonCenter_1F_Text_HandedRubyToCelio
	waitmessage
	waitfanfare
	call EventScript_RestorePrevTextColor
	closemessage
	applymovement LOCALID_CELIO, OneIsland_PokemonCenter_1F_Movement_CelioPutGemInMachine
	waitmovement 0
	playse SE_CLICK
	call OneIsland_PokemonCenter_1F_EventScript_SetRubyMetatile
	special DrawWholeMapView
	delay 30
	applymovement LOCALID_CELIO, Common_Movement_FacePlayer
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_MayIAskOneMoreFavor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_DeclineHelpCelio
	goto OneIsland_PokemonCenter_1F_EventScript_GiveRainbowPass
	end

OneIsland_PokemonCenter_1F_EventScript_DeclineHelpCelio::
	msgbox OneIsland_PokemonCenter_1F_Text_PleaseINeedYourHelp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_DeclineHelpCelio
	goto OneIsland_PokemonCenter_1F_EventScript_GiveRainbowPass
	end

OneIsland_PokemonCenter_1F_EventScript_GiveRainbowPass::
	msgbox OneIsland_PokemonCenter_1F_Text_AnotherGemstoneInSeviiIslands
	removeitem ITEM_RUBY
	removeitem ITEM_TRI_PASS
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5
	additem ITEM_RAINBOW_PASS
	setflag FLAG_SYS_SEVII_MAP_4567
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message OneIsland_PokemonCenter_1F_Text_ReturnedTriPassForRainbowPass
	waitmessage
	waitfanfare
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message OneIsland_PokemonCenter_1F_Text_ObtainedExtraMapPage
	waitmessage
	waitfanfare
	call EventScript_RestorePrevTextColor
	goto OneIsland_PokemonCenter_1F_EventScript_ExplainRainbowPass
	end

OneIsland_PokemonCenter_1F_EventScript_CelioWaitingForRuby::
	msgbox OneIsland_PokemonCenter_1F_Text_TryingToFindGem
	release
	end

OneIsland_PokemonCenter_1F_EventScript_CelioRequestRuby::
	msgbox OneIsland_PokemonCenter_1F_Text_CelioCaughtMoreMonMaybeICanBeUseful
	applymovement LOCALID_CELIO, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_YoullBeTradingFromTrainersFarAway
	applymovement LOCALID_CELIO, Common_Movement_FacePlayer
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_NeedsSpecialGemstone
	setvar VAR_MAP_SCENE_MT_EMBER_EXTERIOR, 1
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 4
	release
	end

OneIsland_PokemonCenter_1F_EventScript_CelioPlayerMissingNationalDex::
	msgbox OneIsland_PokemonCenter_1F_Text_CelioImModifyingMyNetworkMachine
	release
	end

OneIsland_PokemonCenter_1F_Movement_CelioCheckMachine::
	walk_in_place_up
	delay_8
	walk_in_place_up
	step_end

OneIsland_PokemonCenter_1F_Movement_CelioPutGemInMachine::
	walk_in_place_faster_up
	walk_in_place_up
	delay_16
	walk_in_place_up
	walk_in_place_up
	step_end

OneIsland_PokemonCenter_1F_EventScript_LittleBoy::
	msgbox OneIsland_PokemonCenter_1F_Text_CameFromPalletDontKnowIt, MSGBOX_NPC
	end

OneIsland_PokemonCenter_1F_EventScript_Hiker::
	msgbox OneIsland_PokemonCenter_1F_Text_EnormousVolcanoOnIsland, MSGBOX_NPC
	end

OneIsland_PokemonCenter_1F_EventScript_BattleGirl::
	lock
	faceplayer
	goto_if_set FLAG_IS_CHAMPION, OneIsland_PokemonCenter_1F_EventScript_BattleGirlHoennLinked
	msgbox OneIsland_PokemonCenter_1F_Text_WishICouldTradeWithBoyfriend
	release
	end

OneIsland_PokemonCenter_1F_EventScript_BattleGirlHoennLinked::
	msgbox OneIsland_PokemonCenter_1F_Text_TradedWithFarAwayBoyfriend
	release
	end

OneIsland_PokemonCenter_1F_EventScript_NetworkMachine::
	lockall
        goto_if_set FLAG_DEFEATED_GIOVANNI_ISLE_CLEAR, OneIsland_PokemonCenter_1F_EventScript_PPP
	goto_if_set FLAG_IS_CHAMPION, OneIsland_PokemonCenter_1F_EventScript_NetworkMachineLinkedWithHoenn
	goto_if_set FLAG_SEVII_DETOUR_FINISHED, OneIsland_PokemonCenter_1F_EventScript_NetworkMachineLinkedWithKanto
	msgbox OneIsland_PokemonCenter_1F_Text_MachineUnderAdjustment
	releaseall
	end

OneIsland_PokemonCenter_1F_EventScript_PPP::
        goto_if_unset FLAG_SEEN_TURO_PPP_INTRO, OneIsland_PokemonCenter_1F_EventScript_PPPFirstContact
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPFirstContact::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPBoot
        msgbox OneIsland_PokemonCenter_1F_Text_TuroFirstContact
        setflag FLAG_SEEN_TURO_PPP_INTRO
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPMenu::
        message OneIsland_PokemonCenter_1F_Text_PPPConnected
        waitmessage
        multichoice 0, 0, MULTI_PPP_TERMINAL, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPAnomalies
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPStatus
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPTuro
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPDisconnect
        end

OneIsland_PokemonCenter_1F_EventScript_PPPStatus::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPStatus
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPTuro::
        msgbox OneIsland_PokemonCenter_1F_Text_TuroTerminal
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomalies::
        goto_if_unset FLAG_DEFEATED_PPP_REGIGIGAS, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet1
        goto_if_unset FLAG_DEFEATED_PPP_REGIDRAGO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet1
        goto_if_unset FLAG_DEFEATED_PPP_REGIELEKI, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet1
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet1::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabase
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPRegigigas
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPRegidrago
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPRegieleki
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2::
        goto_if_unset FLAG_DEFEATED_PPP_ZERAORA, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2Menu
        goto_if_unset FLAG_DEFEATED_PPP_MELOETTA, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2Menu
        goto_if_unset FLAG_DEFEATED_PPP_JIRACHI, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet2
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_2, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPZeraora
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPMeloetta
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPJirachi
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3::
        goto_if_unset FLAG_DEFEATED_PPP_TORNADUS, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3Menu
        goto_if_unset FLAG_DEFEATED_PPP_THUNDURUS, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3Menu
        goto_if_unset FLAG_DEFEATED_PPP_LANDORUS, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet3
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_3, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPTornadus
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPThundurus
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPLandorus
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4::
        goto_if_unset FLAG_DEFEATED_PPP_RESHIRAM, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4Menu
        goto_if_unset FLAG_DEFEATED_PPP_ZEKROM, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4Menu
        goto_if_unset FLAG_DEFEATED_PPP_VICTINI, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet4
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_4, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPReshiram
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPZekrom
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPVictini
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5::
        goto_if_unset FLAG_DEFEATED_PPP_COBALION, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5Menu
        goto_if_unset FLAG_DEFEATED_PPP_TERRAKION, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5Menu
        goto_if_unset FLAG_DEFEATED_PPP_VIRIZION, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet5
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_5, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPCobalion
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPTerrakion
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPVirizion
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6::
        goto_if_unset FLAG_DEFEATED_PPP_XERNEAS, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6Menu
        goto_if_unset FLAG_DEFEATED_PPP_YVELTAL, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6Menu
        goto_if_unset FLAG_DEFEATED_PPP_ZYGARDE, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet6
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_6, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPXerneas
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPYveltal
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPZygarde
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7::
        goto_if_unset FLAG_DEFEATED_PPP_MARSHADOW, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7Menu
        goto_if_unset FLAG_DEFEATED_PPP_DIANCIE, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7Menu
        goto_if_unset FLAG_DEFEATED_PPP_MAGEARNA, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet7
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_7, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPMarshadow
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPDiancie
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPMagearna
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8::
        goto_if_unset FLAG_DEFEATED_PPP_CALYREX, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8Menu
        goto_if_unset FLAG_DEFEATED_PPP_GLASTRIER, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8Menu
        goto_if_unset FLAG_DEFEATED_PPP_SPECTRIER, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet8
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_8, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPCalyrex
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPGlastrier
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPSpectrier
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9::
        goto_if_unset FLAG_DEFEATED_PPP_ZACIAN, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9Menu
        goto_if_unset FLAG_DEFEATED_PPP_ZAMAZENTA, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9Menu
        goto_if_unset FLAG_DEFEATED_PPP_KELDEO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet10

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet9
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_9, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPZacian
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPZamazenta
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPKeldeo
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet10::
        goto_if_unset FLAG_DEFEATED_PPP_KYUREM, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet10Menu
        goto_if_unset FLAG_DEFEATED_PPP_HOOPA, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet10Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet11

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet10Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet10
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_10, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPKyurem
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPHoopa
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet11::
        goto_if_unset FLAG_DEFEATED_PPP_ARCEUS, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet11Menu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraBreach

OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet11Menu::
        message OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet11
        waitmessage
        multichoice 0, 0, MULTI_PPP_ANOMALIES_11, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPArceus
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPUltraBreach::
        goto_if_set FLAG_SEEN_PPP_ULTRA_BREACH, OneIsland_PokemonCenter_1F_EventScript_PPPUltraMenu
        msgbox OneIsland_PokemonCenter_1F_Text_PPPTemporalPolice1
        msgbox OneIsland_PokemonCenter_1F_Text_PPPTemporalPolice2
        msgbox OneIsland_PokemonCenter_1F_Text_PPPTuroUltraResponse
        setflag FLAG_SEEN_PPP_ULTRA_BREACH
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraMenu

OneIsland_PokemonCenter_1F_EventScript_PPPUltraMenu::
        message OneIsland_PokemonCenter_1F_Text_PPPUltraDatabase
        waitmessage
        multichoice 0, 0, MULTI_PPP_ULTRA_MAIN, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPUltraBeastBalls
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPUltraBody
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPUltraMind
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPUltraFlex
        case 4, OneIsland_PokemonCenter_1F_EventScript_PPPUltraSmile
        case 5, OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end


// ============================================================
// BEAST BALL
// ============================================================

OneIsland_PokemonCenter_1F_EventScript_PPPUltraBeastBalls::
        checkitemspace ITEM_BEAST_BALL, 10
        goto_if_eq VAR_RESULT, FALSE, OneIsland_PokemonCenter_1F_EventScript_PPPUltraNoBallSpace
        giveitem ITEM_BEAST_BALL, 10
        msgbox OneIsland_PokemonCenter_1F_Text_PPPUltraBeastBallsReceived
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraMenu

OneIsland_PokemonCenter_1F_EventScript_PPPUltraNoBallSpace::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPUltraNoBallSpace
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraMenu


// ============================================================
// BODY
// ============================================================

OneIsland_PokemonCenter_1F_EventScript_PPPUltraBody::
        message OneIsland_PokemonCenter_1F_Text_PPPUltraBody
        waitmessage
        multichoice 0, 0, MULTI_PPP_ULTRA_BODY, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPBuzzwole
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPPheromosa
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPGuzzlord
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPUltraMenu
        end


// ============================================================
// MIND
// ============================================================

OneIsland_PokemonCenter_1F_EventScript_PPPUltraMind::
        message OneIsland_PokemonCenter_1F_Text_PPPUltraMind
        waitmessage
        multichoice 0, 0, MULTI_PPP_ULTRA_MIND, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPCelesteela
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPKartana
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPXurkitree
        case 3, OneIsland_PokemonCenter_1F_EventScript_PPPUltraMenu
        end


// ============================================================
// FLEX
// ============================================================

OneIsland_PokemonCenter_1F_EventScript_PPPUltraFlex::
        message OneIsland_PokemonCenter_1F_Text_PPPUltraFlex
        waitmessage
        multichoice 0, 0, MULTI_PPP_ULTRA_FLEX, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPStakataka
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPBlacephalon
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPUltraMenu
        end


// ============================================================
// BODY ENCOUNTERS
// Nessun flag: sempre ripetibili
// ============================================================

OneIsland_PokemonCenter_1F_EventScript_PPPUltraSmile::
        message OneIsland_PokemonCenter_1F_Text_PPPUltraSmile
        waitmessage
        multichoice 0, 0, MULTI_PPP_ULTRA_SMILE, TRUE
        switch VAR_RESULT
        case 0, OneIsland_PokemonCenter_1F_EventScript_PPPPoipole
        case 1, OneIsland_PokemonCenter_1F_EventScript_PPPNihilego
        case 2, OneIsland_PokemonCenter_1F_EventScript_PPPUltraMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPBuzzwole::
        setwildbattle SPECIES_BUZZWOLE, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraBody
        end

OneIsland_PokemonCenter_1F_EventScript_PPPPheromosa::
        setwildbattle SPECIES_PHEROMOSA, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraBody
        end

OneIsland_PokemonCenter_1F_EventScript_PPPGuzzlord::
        setwildbattle SPECIES_GUZZLORD, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraBody
        end


// ============================================================
// MIND ENCOUNTERS
// ============================================================

OneIsland_PokemonCenter_1F_EventScript_PPPCelesteela::
        setwildbattle SPECIES_CELESTEELA, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraMind
        end

OneIsland_PokemonCenter_1F_EventScript_PPPKartana::
        setwildbattle SPECIES_KARTANA, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraMind
        end

OneIsland_PokemonCenter_1F_EventScript_PPPXurkitree::
        setwildbattle SPECIES_XURKITREE, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraMind
        end


// ============================================================
// FLEX ENCOUNTERS
// ============================================================

OneIsland_PokemonCenter_1F_EventScript_PPPStakataka::
        setwildbattle SPECIES_STAKATAKA, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraFlex
        end

OneIsland_PokemonCenter_1F_EventScript_PPPBlacephalon::
        setwildbattle SPECIES_BLACEPHALON, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraFlex
        end

OneIsland_PokemonCenter_1F_EventScript_PPPPoipole::
        setwildbattle SPECIES_POIPOLE, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraSmile
        end

OneIsland_PokemonCenter_1F_EventScript_PPPNihilego::
        setwildbattle SPECIES_NIHILEGO, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto OneIsland_PokemonCenter_1F_EventScript_PPPUltraSmile
        end

OneIsland_PokemonCenter_1F_EventScript_PPPArceus::
        goto_if_set FLAG_DEFEATED_PPP_ARCEUS, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet11
        msgbox OneIsland_PokemonCenter_1F_Text_PPPArceusSignal, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet11
        setwildbattle SPECIES_ARCEUS, 100, ITEM_TM100
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteArceus
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteArceus
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteArceus::
        setflag FLAG_DEFEATED_PPP_ARCEUS
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet11::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet11
        end

OneIsland_PokemonCenter_1F_EventScript_PPPKyurem::
        goto_if_set FLAG_DEFEATED_PPP_KYUREM, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet10
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet10
        setwildbattle SPECIES_KYUREM, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteKyurem
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteKyurem
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPHoopa::
        goto_if_set FLAG_DEFEATED_PPP_HOOPA, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet10
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet10
        setwildbattle SPECIES_HOOPA, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteHoopa
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteHoopa
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteKyurem::
        setflag FLAG_DEFEATED_PPP_KYUREM
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteHoopa::
        setflag FLAG_DEFEATED_PPP_HOOPA
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet10::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet10
        end

OneIsland_PokemonCenter_1F_EventScript_PPPZacian::
        goto_if_set FLAG_DEFEATED_PPP_ZACIAN, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet9
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9
        setwildbattle SPECIES_ZACIAN, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZacian
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZacian
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPZamazenta::
        goto_if_set FLAG_DEFEATED_PPP_ZAMAZENTA, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet9
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9
        setwildbattle SPECIES_ZAMAZENTA, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZamazenta
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZamazenta
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPKeldeo::
        goto_if_set FLAG_DEFEATED_PPP_KELDEO, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet9
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9
        setwildbattle SPECIES_KELDEO, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteKeldeo
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteKeldeo
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZacian::
        setflag FLAG_DEFEATED_PPP_ZACIAN
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZamazenta::
        setflag FLAG_DEFEATED_PPP_ZAMAZENTA
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteKeldeo::
        setflag FLAG_DEFEATED_PPP_KELDEO
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet9::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet9
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCalyrex::
        goto_if_set FLAG_DEFEATED_PPP_CALYREX, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet8
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8
        setwildbattle SPECIES_CALYREX, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteCalyrex
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteCalyrex
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPGlastrier::
        goto_if_set FLAG_DEFEATED_PPP_GLASTRIER, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet8
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8
        setwildbattle SPECIES_GLASTRIER, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteGlastrier
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteGlastrier
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPSpectrier::
        goto_if_set FLAG_DEFEATED_PPP_SPECTRIER, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet8
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8
        setwildbattle SPECIES_SPECTRIER, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteSpectrier
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteSpectrier
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteCalyrex::
        setflag FLAG_DEFEATED_PPP_CALYREX
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteGlastrier::
        setflag FLAG_DEFEATED_PPP_GLASTRIER
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteSpectrier::
        setflag FLAG_DEFEATED_PPP_SPECTRIER
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet8::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet8
        end

OneIsland_PokemonCenter_1F_EventScript_PPPMarshadow::
        goto_if_set FLAG_DEFEATED_PPP_MARSHADOW, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet7
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7
        setwildbattle SPECIES_MARSHADOW, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteMarshadow
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteMarshadow
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPDiancie::
        goto_if_set FLAG_DEFEATED_PPP_DIANCIE, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet7
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7
        setwildbattle SPECIES_DIANCIE, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteDiancie
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteDiancie
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPMagearna::
        goto_if_set FLAG_DEFEATED_PPP_MAGEARNA, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet7
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7
        setwildbattle SPECIES_MAGEARNA, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteMagearna
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteMagearna
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteMarshadow::
        setflag FLAG_DEFEATED_PPP_MARSHADOW
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteDiancie::
        setflag FLAG_DEFEATED_PPP_DIANCIE
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteMagearna::
        setflag FLAG_DEFEATED_PPP_MAGEARNA
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet7::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet7
        end

OneIsland_PokemonCenter_1F_EventScript_PPPXerneas::
        goto_if_set FLAG_DEFEATED_PPP_XERNEAS, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet6
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6
        setwildbattle SPECIES_XERNEAS, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteXerneas
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteXerneas
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPYveltal::
        goto_if_set FLAG_DEFEATED_PPP_YVELTAL, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet6
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6
        setwildbattle SPECIES_YVELTAL, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteYveltal
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteYveltal
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPZygarde::
        goto_if_set FLAG_DEFEATED_PPP_ZYGARDE, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet6
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6
        setwildbattle SPECIES_ZYGARDE, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZygarde
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZygarde
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteXerneas::
        setflag FLAG_DEFEATED_PPP_XERNEAS
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteYveltal::
        setflag FLAG_DEFEATED_PPP_YVELTAL
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZygarde::
        setflag FLAG_DEFEATED_PPP_ZYGARDE
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet6::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet6
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCobalion::
        goto_if_set FLAG_DEFEATED_PPP_COBALION, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet5
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5
        setwildbattle SPECIES_COBALION, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteCobalion
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteCobalion
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPTerrakion::
        goto_if_set FLAG_DEFEATED_PPP_TERRAKION, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet5
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5
        setwildbattle SPECIES_TERRAKION, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteTerrakion
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteTerrakion
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPVirizion::
        goto_if_set FLAG_DEFEATED_PPP_VIRIZION, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet5
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5
        setwildbattle SPECIES_VIRIZION, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteVirizion
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteVirizion
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteCobalion::
        setflag FLAG_DEFEATED_PPP_COBALION
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteTerrakion::
        setflag FLAG_DEFEATED_PPP_TERRAKION
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteVirizion::
        setflag FLAG_DEFEATED_PPP_VIRIZION
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet5::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet5
        end

OneIsland_PokemonCenter_1F_EventScript_PPPReshiram::
        goto_if_set FLAG_DEFEATED_PPP_RESHIRAM, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet4
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4
        setwildbattle SPECIES_RESHIRAM, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteReshiram
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteReshiram
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPZekrom::
        goto_if_set FLAG_DEFEATED_PPP_ZEKROM, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet4
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4
        setwildbattle SPECIES_ZEKROM, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZekrom
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZekrom
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPVictini::
        goto_if_set FLAG_DEFEATED_PPP_VICTINI, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet4
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4
        setwildbattle SPECIES_VICTINI, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteVictini
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteVictini
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteReshiram::
        setflag FLAG_DEFEATED_PPP_RESHIRAM
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZekrom::
        setflag FLAG_DEFEATED_PPP_ZEKROM
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteVictini::
        setflag FLAG_DEFEATED_PPP_VICTINI
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet4::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet4
        end

OneIsland_PokemonCenter_1F_EventScript_PPPTornadus::
        goto_if_set FLAG_DEFEATED_PPP_TORNADUS, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet3
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3
        setwildbattle SPECIES_TORNADUS, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteTornadus
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteTornadus
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPThundurus::
        goto_if_set FLAG_DEFEATED_PPP_THUNDURUS, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet3
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3
        setwildbattle SPECIES_THUNDURUS, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteThundurus
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteThundurus
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPLandorus::
        goto_if_set FLAG_DEFEATED_PPP_LANDORUS, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet3
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3
        setwildbattle SPECIES_LANDORUS, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteLandorus
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteLandorus
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteTornadus::
        setflag FLAG_DEFEATED_PPP_TORNADUS
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteThundurus::
        setflag FLAG_DEFEATED_PPP_THUNDURUS
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteLandorus::
        setflag FLAG_DEFEATED_PPP_LANDORUS
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet3::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet3
        end

OneIsland_PokemonCenter_1F_EventScript_PPPZeraora::
        goto_if_set FLAG_DEFEATED_PPP_ZERAORA, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet2
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2
        setwildbattle SPECIES_ZERAORA, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZeraora
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZeraora
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPMeloetta::
        goto_if_set FLAG_DEFEATED_PPP_MELOETTA, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet2
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2
        setwildbattle SPECIES_MELOETTA, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteMeloetta
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteMeloetta
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPJirachi::
        goto_if_set FLAG_DEFEATED_PPP_JIRACHI, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet2
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2
        setwildbattle SPECIES_JIRACHI, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteJirachi
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteJirachi
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteZeraora::
        setflag FLAG_DEFEATED_PPP_ZERAORA
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteMeloetta::
        setflag FLAG_DEFEATED_PPP_MELOETTA
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteJirachi::
        setflag FLAG_DEFEATED_PPP_JIRACHI
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolvedSet2::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomaliesSet2
        end

OneIsland_PokemonCenter_1F_EventScript_PPPRegigigas::
        goto_if_set FLAG_DEFEATED_PPP_REGIGIGAS, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolved
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomalies
        setwildbattle SPECIES_REGIGIGAS, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteRegigigas
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteRegigigas
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPRegidrago::
        goto_if_set FLAG_DEFEATED_PPP_REGIDRAGO, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolved
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomalies
        setwildbattle SPECIES_REGIDRAGO, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteRegidrago
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteRegidrago
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPRegieleki::
        goto_if_set FLAG_DEFEATED_PPP_REGIELEKI, OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolved
        msgbox OneIsland_PokemonCenter_1F_Text_PPPSignalLocked, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, OneIsland_PokemonCenter_1F_EventScript_PPPAnomalies
        setwildbattle SPECIES_REGIELEKI, 70
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteRegieleki
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_PokemonCenter_1F_EventScript_PPPCompleteRegieleki
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteRegigigas::
        setflag FLAG_DEFEATED_PPP_REGIGIGAS
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteRegidrago::
        setflag FLAG_DEFEATED_PPP_REGIDRAGO
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPCompleteRegieleki::
        setflag FLAG_DEFEATED_PPP_REGIELEKI
        goto OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved

OneIsland_PokemonCenter_1F_EventScript_PPPEncounterResolved::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAnomalyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPMenu
        end

OneIsland_PokemonCenter_1F_EventScript_PPPAlreadyResolved::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved
        goto OneIsland_PokemonCenter_1F_EventScript_PPPAnomalies
        end

OneIsland_PokemonCenter_1F_EventScript_PPPDisconnect::
        msgbox OneIsland_PokemonCenter_1F_Text_PPPDisconnect
        releaseall
        end

OneIsland_PokemonCenter_1F_Text_PPPBoot::
        .string "NETWORK LINK: TIME MACHINE\p"
        .string "PARADISE PROTECTION\n"
        .string "PROTOCOL\p"
        .string "...$"

OneIsland_PokemonCenter_1F_Text_TuroFirstContact::
        .string "TURO: Hey! Can you hear me?\p"
        .string "I'm PROF. TURO.\n"
        .string "I need your help.\p"
        .string "The TIME MACHINE has made\n"
        .string "contact with something...\p"
        .string "Your terminal should be showing\n"
        .string "a PPP lock.\p"
        .string "PARADISE PROTECTION PROTOCOL.\p"
        .string "If you can access it from your\n"
        .string "side, we may be able to stabilize\n"
        .string "the connection.$"

OneIsland_PokemonCenter_1F_Text_PPPConnected::
        .string "NETWORK LINK: TIME MACHINE\p"
        .string "PPP CONNECTION: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabase::
        .string "PPP ANOMALY DATABASE$"

OneIsland_PokemonCenter_1F_Text_PPPTemporalPolice1::
        .string "TEMPORAL POLICE: WHO ARE YOU?\n"
        .string "WHAT ARE YOU DOING HERE?$"

OneIsland_PokemonCenter_1F_Text_PPPTemporalPolice2::
        .string "...THERE'S NO TIME.\p"
        .string "THE ULTRA BEASTS ARE COMING!$"

OneIsland_PokemonCenter_1F_Text_PPPTuroUltraResponse::
        .string "TURO: WHAT?\p"
        .string "...OH. ALL RIGHT.$"

OneIsland_PokemonCenter_1F_Text_PPPUltraDatabase::
        .string "ULTRA BREACH DATABASE$"

OneIsland_PokemonCenter_1F_Text_PPPUltraBody::
        .string "ULTRA SIGNAL: BODY$"

OneIsland_PokemonCenter_1F_Text_PPPUltraMind::
        .string "ULTRA SIGNAL: MIND$"

OneIsland_PokemonCenter_1F_Text_PPPUltraFlex::
        .string "ULTRA SIGNAL: FLEX$"

OneIsland_PokemonCenter_1F_Text_PPPUltraSmile::
        .string "ULTRA SIGNAL: SMILE$"

OneIsland_PokemonCenter_1F_Text_PPPUltraBeastBallsReceived::
        .string "10 BEAST BALLS RECEIVED.$"

OneIsland_PokemonCenter_1F_Text_PPPUltraNoBallSpace::
        .string "NOT ENOUGH BAG SPACE.$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet11::
        .string "PPP ANOMALY DATABASE\p"
        .string "FINAL SIGNAL: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPArceusSignal::
        .string "PPP: UNKNOWN SIGNAL.\p"
        .string "TEMPORAL COORDINATES CANNOT\n"
        .string "BE IDENTIFIED.\p"
        .string "ESTABLISH CONNECTION?$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet10::
        .string "PPP ANOMALY DATABASE\p"
        .string "SIGNAL GROUP 10: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet9::
        .string "PPP ANOMALY DATABASE\p"
        .string "SIGNAL GROUP 09: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet8::
        .string "PPP ANOMALY DATABASE\p"
        .string "SIGNAL GROUP 08: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet7::
        .string "PPP ANOMALY DATABASE\p"
        .string "SIGNAL GROUP 07: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet6::
        .string "PPP ANOMALY DATABASE\p"
        .string "SIGNAL GROUP 06: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet5::
        .string "PPP ANOMALY DATABASE\p"
        .string "SIGNAL GROUP 05: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet4::
        .string "PPP ANOMALY DATABASE\p"
        .string "SIGNAL GROUP 04: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet3::
        .string "PPP ANOMALY DATABASE\p"
        .string "SIGNAL GROUP 03: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyDatabaseSet2::
        .string "PPP ANOMALY DATABASE\p"
        .string "SIGNAL GROUP 02: ACTIVE$"

OneIsland_PokemonCenter_1F_Text_PPPStatus::
        .string "PPP STATUS:\p"
        .string "TIME MACHINE LINK STABLE.\p"
        .string "ANOMALOUS SIGNALS DETECTED.$"

OneIsland_PokemonCenter_1F_Text_TuroTerminal::
        .string "TURO: I'm still here.\p"
        .string "These signals don't belong\n"
        .string "to my timeline.\p"
        .string "Be careful when you establish\n"
        .string "a connection.$"

OneIsland_PokemonCenter_1F_Text_PPPSignalLocked::
        .string "PPP: SIGNAL LOCKED.\p"
        .string "TEMPORAL COORDINATES\n"
        .string "STABILIZED.\p"
        .string "BEGIN ENCOUNTER?$"

OneIsland_PokemonCenter_1F_Text_PPPAnomalyResolved::
        .string "PPP: ANOMALY RESOLVED.\p"
        .string "SIGNAL ARCHIVED.$"

OneIsland_PokemonCenter_1F_Text_PPPAlreadyResolved::
        .string "PPP: SIGNAL ALREADY RESOLVED.$"

OneIsland_PokemonCenter_1F_Text_PPPDisconnect::
        .string "PPP CONNECTION TERMINATED.$"

OneIsland_PokemonCenter_1F_EventScript_NetworkMachineLinkedWithKanto::
	msgbox OneIsland_PokemonCenter_1F_Text_MachineLinkedWithKanto
	releaseall
	end

OneIsland_PokemonCenter_1F_EventScript_NetworkMachineLinkedWithHoenn::
	msgbox OneIsland_PokemonCenter_1F_Text_MachineLinkedWithKantoAndHoenn
	releaseall
	end

OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandTriggerTop::
	lockall
	setvar VAR_TEMP_1, 1
	goto OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandScene
	end

OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandTriggerMidTop::
	lockall
	setvar VAR_TEMP_1, 2
	goto OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandScene
	end

OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandTriggerMidBottom::
	lockall
	setvar VAR_TEMP_1, 3
	goto OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandScene
	end

OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandTriggerBottom::
	lockall
	setvar VAR_TEMP_1, 4
	goto OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandScene
	end

OneIsland_PokemonCenter_1F_EventScript_LeaveOneIslandScene::
	textcolor NPC_TEXT_COLOR_MALE
	playse SE_PIN
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_BillOhHeyPlayer
	closemessage
	call_if_eq VAR_TEMP_1, 1, OneIsland_PokemonCenter_1F_EventScript_PlayerWalkToBillTop
	call_if_eq VAR_TEMP_1, 2, OneIsland_PokemonCenter_1F_EventScript_PlayerWalkToBillMidTop
	call_if_eq VAR_TEMP_1, 3, OneIsland_PokemonCenter_1F_EventScript_PlayerWalkToBillMidBottom
	call_if_eq VAR_TEMP_1, 4, OneIsland_PokemonCenter_1F_EventScript_PlayerWalkToBillBottom
	delay 10
	msgbox OneIsland_PokemonCenter_1F_Text_BillWeGotItDone
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_CelioJobWentQuick
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	applymovement LOCALID_CELIO, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_BillYouveLearnedALot
	msgbox OneIsland_PokemonCenter_1F_Text_CelioOhReallyEhehe
	closemessage
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 10
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 15
	msgbox OneIsland_PokemonCenter_1F_Text_BillWeShouldHeadBackToKanto
	closemessage
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 15
	applymovement LOCALID_CELIO, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox OneIsland_PokemonCenter_1F_Text_CelioPromiseIllShowYouAroundSometime
	closemessage
	delay 25
	applymovement LOCALID_PLAYER, OneIsland_PokemonCenter_1F_Movement_PlayerExit
	applymovement LOCALID_ONE_ISLAND_POKEMON_CENTER_BILL, OneIsland_PokemonCenter_1F_Movement_BillExit
	waitmovement 0
	playse SE_EXIT
	setflag FLAG_HIDE_ONE_ISLAND_POKECENTER_BILL
	setvar VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 3
	clearflag FLAG_HIDE_CINNABAR_BILL
	setvar VAR_MAP_SCENE_CINNABAR_ISLAND, 3
	setvar VAR_0x8004, SEAGALLOP_ONE_ISLAND
	setvar VAR_0x8006, SEAGALLOP_CINNABAR_ISLAND
	goto EventScript_SetSail
	end

OneIsland_PokemonCenter_1F_EventScript_PlayerWalkToBillTop::
	applymovement LOCALID_PLAYER, OneIsland_PokemonCenter_1F_Movement_PlayerWalkToBillTop
	waitmovement 0
	return

OneIsland_PokemonCenter_1F_EventScript_PlayerWalkToBillMidTop::
	applymovement LOCALID_PLAYER, OneIsland_PokemonCenter_1F_Movement_PlayerWalkToBillMidTop
	waitmovement 0
	return

OneIsland_PokemonCenter_1F_EventScript_PlayerWalkToBillMidBottom::
	applymovement LOCALID_PLAYER, OneIsland_PokemonCenter_1F_Movement_PlayerWalkToBillMidBottom
	waitmovement 0
	return

OneIsland_PokemonCenter_1F_EventScript_PlayerWalkToBillBottom::
	applymovement LOCALID_PLAYER, OneIsland_PokemonCenter_1F_Movement_PlayerWalkToBillBottom
	waitmovement 0
	return

OneIsland_PokemonCenter_1F_Movement_PlayerWalkToBillTop::
	walk_right
	walk_down
	walk_in_place_faster_right
	step_end

OneIsland_PokemonCenter_1F_Movement_PlayerWalkToBillMidTop::
	walk_right
	step_end

OneIsland_PokemonCenter_1F_Movement_PlayerWalkToBillMidBottom::
	walk_right
	walk_up
	walk_in_place_faster_right
	step_end

OneIsland_PokemonCenter_1F_Movement_PlayerWalkToBillBottom::
	walk_right
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

@ Unused
OneIsland_PokemonCenter_1F_Movement_DelayWalkInPlaceLeft::
	delay_16
	delay_16
	delay_4
	walk_in_place_faster_left
	step_end

@ Unused
OneIsland_PokemonCenter_1F_Movement_WalkInPlaceDown::
	walk_in_place_fast_down
	step_end

OneIsland_PokemonCenter_1F_Movement_PlayerExit::
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

OneIsland_PokemonCenter_1F_Movement_BillExit::
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

OneIsland_PokemonCenter_1F_Text_CelioWhatHappened::
      .string "CELIO: What happened?!\n"
      .string "Did you see that?\p"
      .string "There's no time to waste.\n"
      .string "Take this!$"

OneIsland_PokemonCenter_1F_Text_CelioReturnToAlteringCave::
      .string "CELIO: Go back to ALTERING CAVE.\p"
      .string "Something is happening there.\n"
      .string "Hurry!$"

OneIsland_PokemonCenter_1F_Text_CelioAlteringCaveReminder::
      .string "CELIO: There's no time to waste!\p"
      .string "Go back to ALTERING CAVE.\n"
      .string "Something is happening there!$"

OneIsland_PokemonCenter_1F_Text_BillHeyThereCelio::
	.string "BILL: Hey, there!\n"
	.string "CELIO!$"

OneIsland_PokemonCenter_1F_Text_CelioCantBelieveYouCameOut::
	.string "CELIO: BILL!\n"
	.string "I can't believe you came out here.$"

OneIsland_PokemonCenter_1F_Text_BillHowsYourResearchComing::
	.string "BILL: Well, absolutely!\n"
	.string "How's your research coming along?\p"
	.string "…Oh, wait a sec.$"

OneIsland_PokemonCenter_1F_Text_ThisIsMyBuddyCelio::
	.string "{PLAYER}, this is my buddy CELIO.\n"
	.string "He's one dedicated PC MANIAC!$"

OneIsland_PokemonCenter_1F_Text_PlayerIsRisingPokemonChamp::
	.string "CELIO, this is {PLAYER}, a rising\n"
	.string "contender as the POKéMON CHAMP!$"

OneIsland_PokemonCenter_1F_Text_PlayerIsReigningPokemonChamp::
	.string "CELIO, this is {PLAYER}, the\n"
	.string "reigning POKéMON CHAMP!$"

OneIsland_PokemonCenter_1F_Text_CelioThatsReallyImpressive::
	.string "CELIO: That's really impressive.\p"
	.string "I hate to say it, but I have zero\n"
	.string "aptitude for battling.\p"
	.string "Anyways, I'm glad to meet you.$"

OneIsland_PokemonCenter_1F_Text_BillBringMeUpToSpeed::
	.string "BILL: So, bring me up to speed.\n"
	.string "How's your machine running?$"

OneIsland_PokemonCenter_1F_Text_CelioPCsCantLinkWithYours::
	.string "CELIO: It's running fine, but we're\n"
	.string "too remote out here.\p"
	.string "The PCs on this island just can't\n"
	.string "link with your PC, BILL.$"

OneIsland_PokemonCenter_1F_Text_BillLetMeHelpYou::
	.string "BILL: Oh, yeah?\n"
	.string "Okay, let me take a look-see.\p"
	.string "…Hang on here…\n"
	.string "I think we can make it work.\l"
	.string "Let me help you, okay?$"

OneIsland_PokemonCenter_1F_Text_CanYouDeliverThisMeteoritePlayer::
	.string "{PLAYER}, can I get you to wait for\n"
	.string "me just a bit?\p"
	.string "…Actually, can I get you to do\n"
	.string "me a favor?\p"
	.string "The island next to this one's\n"
	.string "called TWO ISLAND.\p"
	.string "There's a guy there that runs\n"
	.string "a GAME CORNER.\p"
	.string "He has this thing for rare rocks\n"
	.string "and gems.\p"
	.string "We keep in touch, being fellow\n"
	.string "maniacs.\p"
	.string "So, can I get you to deliver this\n"
	.string "METEORITE to him?$"

OneIsland_PokemonCenter_1F_Text_AcceptedMeteoriteFromBill::
	.string "{PLAYER} accepted the METEORITE\n"
	.string "from BILL.$"

OneIsland_PokemonCenter_1F_Text_CelioPleaseTakeThis::
	.string "CELIO: {PLAYER}, if you are going\n"
	.string "to TWO ISLAND, please take this.$"

OneIsland_PokemonCenter_1F_Text_PassLetsYouTravelBetweenIslands::
	.string "It's a PASS for the ferry service\n"
	.string "serving the local islands.\p"
	.string "It will let you travel between the\n"
	.string "ISLANDS ONE, TWO, and THREE.\p"
	.string "Oh, you should have this, too.$"

OneIsland_PokemonCenter_1F_Text_ReceivedExtraPageForTownMap::
	.string "{PLAYER} received an extra page\n"
	.string "for the ISLANDS MAP!$"

OneIsland_PokemonCenter_1F_Text_ReceivedTownMap::
	.string "{PLAYER} received\n"
	.string "a extra MAP!$"

OneIsland_PokemonCenter_1F_Text_BillCatchYouLater::
	.string "BILL: I'll catch you later!\n"
	.string "Say hi to the guy for me!$"

OneIsland_PokemonCenter_1F_Text_HmmHowAboutLikeThis::
	.string "Hmm…\p"
	.string "How about we try this like this…$"

OneIsland_PokemonCenter_1F_Text_GotPCWorkingStrollAWhileMore::
	.string "Oh, hey, {PLAYER}!\p"
	.string "Did you see?\n"
	.string "We got the PC working!\p"
	.string "I've got a few things to show\n"
	.string "CELIO here.\p"
	.string "Can you go out on a stroll or\n"
	.string "something for a while more?$"

OneIsland_PokemonCenter_1F_Text_SorryForBeingPoorHost::
	.string "I'm sorry for taking up so much of\n"
	.string "BILL's time.\p"
	.string "I'm also sorry for being such a \n"
	.string "poor host on your visit here.$"

OneIsland_PokemonCenter_1F_Text_UsualPCServicesUnavailable::
	.string "The usual PC services aren't\n"
	.string "available…$"

OneIsland_PokemonCenter_1F_Text_BillOhHeyPlayer::
	.string "BILL: Oh, hey!\n"
	.string "{PLAYER}!$"

OneIsland_PokemonCenter_1F_Text_BillWeGotItDone::
	.string "BILL: What kept you so long?\n"
	.string "Been out having a good time?\p"
	.string "We got it done.\n"
	.string "The PCs are up and running!$"

OneIsland_PokemonCenter_1F_Text_CelioJobWentQuick::
	.string "CELIO: The job went incredibly\n"
	.string "quick.\p"
	.string "BILL is one amazing guy…$"

OneIsland_PokemonCenter_1F_Text_BillYouveLearnedALot::
	.string "BILL: No, no! There was almost\n"
	.string "nothing left for me to do.\p"
	.string "CELIO, I have to hand it to you.\n"
	.string "You've learned a lot.$"

OneIsland_PokemonCenter_1F_Text_CelioOhReallyEhehe::
	.string "CELIO: Oh, really?\n"
	.string "Ehehe…$"

OneIsland_PokemonCenter_1F_Text_BillWeShouldHeadBackToKanto::
	.string "BILL: Well, there you have it.\n"
	.string "I'm finished with the job.\l"
	.string "We should head back to KANTO.\p"
	.string "CELIO, I'll be seeing you again.$"

OneIsland_PokemonCenter_1F_Text_CelioPromiseIllShowYouAroundSometime::
	.string "CELIO: {PLAYER}, I'm really sorry\n"
	.string "that we sent you off alone today.\p"
	.string "I promise, I will show you around\n"
	.string "these islands sometime.$"

OneIsland_PokemonCenter_1F_Text_CelioImModifyingMyNetworkMachine::
	.string "CELIO: Hello!\n"
	.string "You look awfully busy as always.\p"
	.string "How am I doing?\p"
	.string "Well, I'm modifying my Network\n"
	.string "Machine.\p"
	.string "When I get done with the machine,\n"
	.string "I hope you'll be first to use it,\l"
	.string "{PLAYER}.$"

OneIsland_PokemonCenter_1F_Text_CelioCaughtMoreMonMaybeICanBeUseful::
	.string "CELIO: {PLAYER}, how have things\n"
	.string "been for you?\p"
	.string "Oh, is that right?\n"
	.string "You've caught more POKéMON.\p"
	.string "Do you know what?\n"
	.string "Maybe I can be useful to you.$"

OneIsland_PokemonCenter_1F_Text_YoullBeTradingFromTrainersFarAway::
	.string "I'm modifying the Network Machine\n"
	.string "right now.\p"
	.string "I'm changing it so it can handle\n"
	.string "trades over long distances.\p"
	.string "When I get finished, you'll be\n"
	.string "trading for exotic POKéMON from\l"
	.string "TRAINERS far away.$"

OneIsland_PokemonCenter_1F_Text_NeedsSpecialGemstone::
	.string "But, there is a slight catch.\p"
	.string "For the link to work, the Machine\n"
	.string "needs a special gemstone.\p"
	.string "It's supposed to be on ONE ISLAND,\n"
	.string "but I haven't found one yet.\p"
	.string "Who knows where it could be.$"

OneIsland_PokemonCenter_1F_Text_TryingToFindGem::
	.string "I was trying to find the gem\n"
	.string "even while I was studying.\p"
	.string "As a result, I've made no headway\n"
	.string "in both my search and studies…\p"
	.string "If I relied on BILL, I'm sure my\n"
	.string "research would progress.\p"
	.string "But this time, I want to try to do\n"
	.string "things by myself.$"

OneIsland_PokemonCenter_1F_Text_OhThats::
	.string "Oh!\n"
	.string "Th-that's…$"

OneIsland_PokemonCenter_1F_Text_HandedRubyToCelio::
	.string "{PLAYER} handed the RUBY\n"
	.string "to CELIO.$"

OneIsland_PokemonCenter_1F_Text_MayIAskOneMoreFavor::
	.string "Thank you!\n"
	.string "{PLAYER}, you're simply amazing.\p"
	.string "… … …  … … …\p"
	.string "Um… May I ask one more giant favor\n"
	.string "of you?$"

OneIsland_PokemonCenter_1F_Text_PleaseINeedYourHelp::
	.string "It… It's not anything weird.\n"
	.string "Please, I need your help.$"

OneIsland_PokemonCenter_1F_Text_AnotherGemstoneInSeviiIslands::
	.string "While I was studying gemstones,\n"
	.string "I discovered something important.\p"
	.string "There is another gem that forms\n"
	.string "a pair with this RUBY.\p"
	.string "That other gemstone is supposed to\n"
	.string "be in the SEVII ISLANDS.\p"
	.string "{PLAYER}, please, I need you to go\n"
	.string "find the other gem.\p"
	.string "{PLAYER}, may I have your ferry\n"
	.string "PASS and the TOWN MAP?$"

OneIsland_PokemonCenter_1F_Text_ReturnedTriPassForRainbowPass::
	.string "{PLAYER} returned the TRI-PASS and\n"
	.string "received the RAINBOW PASS.$"

OneIsland_PokemonCenter_1F_Text_ObtainedExtraMapPage::
	.string "Obtained an extra page for the\n"
	.string "TOWN MAP!$"

OneIsland_PokemonCenter_1F_Text_PassLetYouGetToAllIslands::
	.string "This is my own ferry PASS.\p"
	.string "It will let you get to all the\n"
	.string "SEVII ISLANDS.\p"
	.string "{PLAYER}, please, I can't do\n"
	.string "it without your help.$"

OneIsland_PokemonCenter_1F_Text_HandedSapphireToCelio::
	.string "{PLAYER} handed the SAPPHIRE\n"
	.string "to CELIO.$"

OneIsland_PokemonCenter_1F_Text_ThankYouGiveMeTime::
	.string "CELIO: So this is the gem that\n"
	.string "forms a pair with the RUBY…\p"
	.string "{PLAYER}, you've gone through a lot\n"
	.string "to get this, didn't you?\p"
	.string "You don't have to tell me. I know\n"
	.string "it wasn't easy.\p"
	.string "Thank you so much!\p"
	.string "Now it's my turn to work for you!\n"
	.string "Please give me a little time.$"

OneIsland_PokemonCenter_1F_Text_OkayThisIsGood::
	.string "Okay, this is good…$"

OneIsland_PokemonCenter_1F_Text_LinkedUpWithLanette::
	.string "I did it!\n"
	.string "I linked up with LANETTE!$"

OneIsland_PokemonCenter_1F_Text_ManagedToLinkWithHoennThankYou::
	.string "{PLAYER}…\n"
	.string "{PLAYER}, I did it!\p"
	.string "I've managed to link up with\n"
	.string "TRAINERS in the HOENN region!\p"
	.string "Finally, the Network Machine is\n"
	.string "fully operational!\p"
	.string "{PLAYER}, I owe it all to you!\p"
	.string "Thanks to you, my dream came\n"
	.string "true…$"

OneIsland_PokemonCenter_1F_Text_WishYouBestOfLuck::
	.string "I…\n"
	.string "I'm not crying.\p"
	.string "That's enough about me!\p"
	.string "{PLAYER}, you're going to keep\n"
	.string "looking for exotic POKéMON, right?\p"
	.string "I wish you the best of luck!$"

OneIsland_PokemonCenter_1F_Text_CelioHearingRumorsAboutYou::
	.string "CELIO: Hello!\p"
	.string "{PLAYER}, I've been hearing rumors\n"
	.string "about you.$"

OneIsland_PokemonCenter_1F_Text_BillsFirstMonWasAbra::
	.string "{PLAYER}, what's your favorite kind\n"
	.string "of POKéMON?\p"
	.string "BILL is a POKéMANIAC, so he loves\n"
	.string "every kind.\p"
	.string "Apparently, the first one he caught\n"
	.string "was an ABRA.$"

OneIsland_PokemonCenter_1F_Text_BillsHometownInGoldenrod::
	.string "By the way, {PLAYER}, you're from\n"
	.string "PALLET TOWN, aren't you?\p"
	.string "I've heard that it's a quiet and\n"
	.string "pleasant place.\p"
	.string "BILL's hometown is GOLDENROD CITY,\n"
	.string "where his folks still live.\p"
	.string "I've heard that it's quite the\n"
	.string "festive, bustling city.\p"
	.string "I'd like to go there one day.$"

OneIsland_PokemonCenter_1F_Text_BillCantStomachMilk::
	.string "{PLAYER}, is there anything that\n"
	.string "you can't stand?\p"
	.string "Apparently, BILL simply can't\n"
	.string "stomach milk at all.$"

OneIsland_PokemonCenter_1F_Text_CameFromPalletDontKnowIt::
	.string "Oh, you're a stranger here!\n"
	.string "Hi! Where did you come from?\p"
	.string "…PALLET TOWN?\n"
	.string "I don't know it!$"

OneIsland_PokemonCenter_1F_Text_EnormousVolcanoOnIsland::
	.string "On this island, there's an enormous\n"
	.string "volcano.\p"
	.string "It hasn't erupted lately, so why\n"
	.string "not enjoy a hike?$"

OneIsland_PokemonCenter_1F_Text_WishICouldTradeWithBoyfriend::
	.string "I wish I could trade POKéMON with\n"
	.string "my boyfriend who lives far away…$"

OneIsland_PokemonCenter_1F_Text_TradedWithFarAwayBoyfriend::
	.string "I traded POKéMON with my boyfriend\n"
	.string "far away!\p"
	.string "Everyone's saying that we can\n"
	.string "thank you and CELIO.\p"
	.string "So, thank you!$"

OneIsland_PokemonCenter_1F_Text_MachineUnderAdjustment::
	.string "Network Machine\n"
	.string "Link Level 0\p"
	.string "…POKéMON Storage System under\n"
	.string "adjustment…$"

OneIsland_PokemonCenter_1F_Text_MachineLinkedWithKanto::
	.string "Network Machine\n"
	.string "Link Level 1\p"
	.string "Link established with the KANTO\n"
	.string "region.$"

OneIsland_PokemonCenter_1F_Text_MachineLinkedWithKantoAndHoenn::
	.string "Network Machine\n"
	.string "Link Level 2\p"
	.string "Link established with the KANTO\n"
	.string "and HOENN regions.$"

OneIsland_PokemonCenter_1F_Text_ObtainedTriPass::
	.string "Obtained the TRI-PASS!$"


OneIsland_PokemonCenter_1F_Text_CelioOakMissing::
    .string "CELIO: RED! Professor OAK is\n"
    .string "missing!\p"
    .string "I've tried contacting him, but\n"
    .string "there's been no response.\p"
    .string "His grandson BLUE is in\n"
    .string "VIRIDIAN CITY.\p"
    .string "The LEAGUE asked him to take over\n"
    .string "the GYM there.\p"
    .string "Please, go talk to him.$"

OneIsland_PokemonCenter_1F_Text_CelioBlueReminder::
    .string "CELIO: Please find BLUE at the\n"
    .string "VIRIDIAN GYM.\p"
    .string "He may know where Professor OAK\n"
    .string "went.$"

OneIsland_PokemonCenter_1F_Text_CelioThreeIslandReminder::
    .string "CELIO: Professor OAK was last seen\n"
    .string "on THREE ISLAND.\p"
    .string "Please find out what happened.$"


OneIsland_PokemonCenter_1F_Text_CelioPostNecrozmaCongratulations::
    .string "CELIO: RED!\n"
    .string "I heard what happened.\p"
    .string "You stopped GIOVANNI once again...\n"
    .string "And this time, for good.\p"
    .string "After everything you've done for\n"
    .string "the SEVII ISLANDS...\p"
    .string "I think this belongs with you.$"

OneIsland_PokemonCenter_1F_Text_ReceivedNSolarizerFromCelio::
    .string "{PLAYER} received the\n"
    .string "N-SOLARIZER!$"

OneIsland_PokemonCenter_1F_Text_CelioPostNecrozmaSolarizer::
    .string "CELIO: I found it while studying\n"
    .string "the strange energy around here.\p"
    .string "I don't know what you'll discover\n"
    .string "with it...\p"
    .string "But if anyone should have it,\n"
    .string "it's you.$"

OneIsland_PokemonCenter_1F_Text_CelioPostNecrozmaDone::
    .string "CELIO: It's finally over, RED.\p"
    .string "You've done more for these islands\n"
    .string "than I could ever repay.$"
