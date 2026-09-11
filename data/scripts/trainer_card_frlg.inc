CeladonCity_GameCorner_EventScript_PhotoPrinter::
        lockall
        message gText_HowMayIServeYou
        waitmessage
        pokemart CeladonCity_GameCorner_MegaStoneMart
        msgbox gText_PleaseComeAgain
        releaseall
        end

        .align 2
CeladonCity_GameCorner_MegaStoneMart::
        .2byte ITEM_VENUSAURITE
        .2byte ITEM_CHARIZARDITE_X
        .2byte ITEM_CHARIZARDITE_Y
        .2byte ITEM_BLASTOISINITE
        .2byte ITEM_BEEDRILLITE
        .2byte ITEM_PIDGEOTITE
        .2byte ITEM_ALAKAZITE
        .2byte ITEM_SLOWBRONITE
        .2byte ITEM_GENGARITE
        .2byte ITEM_KANGASKHANITE
        .2byte ITEM_PINSIRITE
        .2byte ITEM_GYARADOSITE
        .2byte ITEM_AERODACTYLITE
        .2byte ITEM_MEWTWONITE_X
        .2byte ITEM_MEWTWONITE_Y
        .2byte ITEM_AMPHAROSITE
        .2byte ITEM_STEELIXITE
        .2byte ITEM_SCIZORITE
        .2byte ITEM_HERACRONITE
        .2byte ITEM_HOUNDOOMINITE
        .2byte ITEM_TYRANITARITE
        .2byte ITEM_SCEPTILITE
        .2byte ITEM_BLAZIKENITE
        .2byte ITEM_SWAMPERTITE
        .2byte ITEM_GARDEVOIRITE
        .2byte ITEM_SABLENITE
        .2byte ITEM_MAWILITE
        .2byte ITEM_AGGRONITE
        .2byte ITEM_MEDICHAMITE
        .2byte ITEM_MANECTITE
        .2byte ITEM_SHARPEDONITE
        .2byte ITEM_CAMERUPTITE
        .2byte ITEM_ALTARIANITE
        .2byte ITEM_BANETTITE
        .2byte ITEM_ABSOLITE
        .2byte ITEM_GLALITITE
        .2byte ITEM_SALAMENCITE
        .2byte ITEM_METAGROSSITE
        .2byte ITEM_LATIASITE
        .2byte ITEM_LATIOSITE
        .2byte ITEM_LOPUNNITE
        .2byte ITEM_GARCHOMPITE
        .2byte ITEM_LUCARIONITE
        .2byte ITEM_ABOMASITE
        .2byte ITEM_GALLADITE
        .2byte ITEM_AUDINITE
        .2byte ITEM_DIANCITE

        @ Mega Stones aggiuntive
        .2byte ITEM_CLEFABLITE
        .2byte ITEM_VICTREEBELITE
        .2byte ITEM_STARMINITE
        .2byte ITEM_DRAGONINITE
        .2byte ITEM_MEGANIUMITE
        .2byte ITEM_FERALIGITE
        .2byte ITEM_SKARMORITE
        .2byte ITEM_FROSLASSITE
        .2byte ITEM_EMBOARITE
        .2byte ITEM_EXCADRITE
        .2byte ITEM_SCOLIPITE
        .2byte ITEM_SCRAFTINITE
        .2byte ITEM_EELEKTROSSITE
        .2byte ITEM_CHANDELURITE
        .2byte ITEM_CHESNAUGHTITE
        .2byte ITEM_DELPHOXITE
        .2byte ITEM_GRENINJITE
        .2byte ITEM_PYROARITE
        .2byte ITEM_FLOETTITE
        .2byte ITEM_MALAMARITE
        .2byte ITEM_BARBARACITE
        .2byte ITEM_DRAGALGITE
        .2byte ITEM_HAWLUCHANITE
        .2byte ITEM_ZYGARDITE
        .2byte ITEM_DRAMPANITE
        .2byte ITEM_FALINKSITE
        .2byte ITEM_HEATRANITE
        .2byte ITEM_DARKRANITE
        .2byte ITEM_ZERAORITE
        .2byte ITEM_RAICHUNITE_X
        .2byte ITEM_RAICHUNITE_Y
        .2byte ITEM_CHIMECHITE
        .2byte ITEM_ABSOLITE_Z
        .2byte ITEM_STARAPTITE
        .2byte ITEM_GARCHOMPITE_Z
        .2byte ITEM_LUCARIONITE_Z
        .2byte ITEM_GOLURKITE
        .2byte ITEM_MEOWSTICITE
        .2byte ITEM_CRABOMINITE
        .2byte ITEM_GOLISOPITE
        .2byte ITEM_MAGEARNITE
        .2byte ITEM_SCOVILLAINITE
        .2byte ITEM_BAXCALIBRITE
        .2byte ITEM_TATSUGIRINITE
        .2byte ITEM_GLIMMORANITE
        .2byte ITEM_NONE

CeladonCity_GameCorner_EventScript_PrintTypeNormal::
	setvar VAR_0x8004, MON_ICON_TINT_NORMAL
	goto CeladonCity_GameCorner_EventScript_PrintPhoto
	end

CeladonCity_GameCorner_EventScript_PrintTypeBlack::
	setvar VAR_0x8004, MON_ICON_TINT_BLACK
	goto CeladonCity_GameCorner_EventScript_PrintPhoto
	end

CeladonCity_GameCorner_EventScript_PrintTypePink::
	setvar VAR_0x8004, MON_ICON_TINT_PINK
	goto CeladonCity_GameCorner_EventScript_PrintPhoto
	end

CeladonCity_GameCorner_EventScript_PrintTypeSepia::
	setvar VAR_0x8004, MON_ICON_TINT_SEPIA
	goto CeladonCity_GameCorner_EventScript_PrintPhoto
	end

CeladonCity_GameCorner_EventScript_PrintPhoto::
	message CeladonCity_GameCorner_Text_BigSmileForPhoto
	waitmessage
	playse MUS_RG_PHOTO
	dofieldeffect FLDEFF_PHOTO_FLASH
	delay 60
	special UpdateTrainerCardPhotoIcons
	msgbox CeladonCity_GameCorner_Text_PrintIsReadyCheckTrainerCard
	hidemoneybox
	releaseall
	end

CeladonCity_GameCorner_EventScript_DeclinePhoto::
	hidemoneybox
	releaseall
	end

CeladonCity_GameCorner_EventScript_NotEnoughMoneyForPhoto::
	msgbox CeladonCity_GameCorner_Text_DontHaveEnoughMoney
	hidemoneybox
	releaseall
	end

FourIsland_House2_EventScript_StickerMan::
	lock
	specialvar VAR_0x8008, StickerManGetBragFlags
	goto_if_unset FLAG_MET_STICKER_MAN, FourIsland_House2_EventScript_MeetStickerMan
	goto_if_set FLAG_MET_STICKER_MAN, FourIsland_House2_EventScript_StickerManAskForBrag
	end

FourIsland_House2_EventScript_MeetStickerMan::
	setflag FLAG_MET_STICKER_MAN
	msgbox FourIsland_House2_Text_WishICouldShowOffStickers
	applymovement LOCALID_STICKER_MAN, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_STICKER_MAN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_STICKER_MAN, Common_Movement_Delay48
	waitmovement 0
	goto_if_eq VAR_0x8008, 0, FourIsland_House2_EventScript_StickerManNothingToBrag
	message FourIsland_House2_Text_GiveYouStickerIfYouBrag
	waitmessage
	goto FourIsland_House2_EventScript_ChooseBrag
	end

FourIsland_House2_EventScript_StickerManAskForBrag::
	applymovement LOCALID_STICKER_MAN, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_0x8008, 0, FourIsland_House2_EventScript_NothingToBragAbout
	message FourIsland_House2_Text_BragAboutWhatToday
	waitmessage
	goto FourIsland_House2_EventScript_ChooseBrag
	end

FourIsland_House2_EventScript_NothingToBragAbout::
	msgbox FourIsland_House2_Text_BragAboutSomethingForMe
	release
	end

FourIsland_House2_EventScript_ChooseBrag::
	switch VAR_0x8008
	case 1, FourIsland_House2_EventScript_ChooseBragHoF
	case 2, FourIsland_House2_EventScript_ChooseBragEggs
	case 4, FourIsland_House2_EventScript_ChooseBragLinkWins
	case 3, FourIsland_House2_EventScript_ChooseBragHoFEggs
	case 5, FourIsland_House2_EventScript_ChooseBragHoFLinkWins
	case 6, FourIsland_House2_EventScript_ChooseBragEggsLinkWins
	case 7, FourIsland_House2_EventScript_ChooseBragHofEggsLinkWins
	end

FourIsland_House2_EventScript_ChooseBragHoF::
	multichoice 15, 8, MULTI_HOF_QUIT, FALSE
	switch VAR_RESULT
	case 0, FourIsland_House2_EventScript_BragHoF
	case 1, FourIsland_House2_EventScript_QuitBrag
	case MULTI_B_PRESSED, FourIsland_House2_EventScript_QuitBrag
	end

FourIsland_House2_EventScript_ChooseBragEggs::
	multichoice 16, 8, MULTI_EGGS_QUIT, FALSE
	switch VAR_RESULT
	case 0, FourIsland_House2_EventScript_BragEggs
	case 1, FourIsland_House2_EventScript_QuitBrag
	case MULTI_B_PRESSED, FourIsland_House2_EventScript_QuitBrag
	end

FourIsland_House2_EventScript_ChooseBragLinkWins::
	multichoice 15, 8, MULTI_VICTORIES_QUIT, FALSE
	switch VAR_RESULT
	case 0, FourIsland_House2_EventScript_BragLinkWins
	case 1, FourIsland_House2_EventScript_QuitBrag
	case MULTI_B_PRESSED, FourIsland_House2_EventScript_QuitBrag
	end

FourIsland_House2_EventScript_ChooseBragHoFEggs::
	multichoice 15, 6, MULTI_HOF_EGGS_QUIT, FALSE
	switch VAR_RESULT
	case 0, FourIsland_House2_EventScript_BragHoF
	case 1, FourIsland_House2_EventScript_BragEggs
	case 2, FourIsland_House2_EventScript_QuitBrag
	case MULTI_B_PRESSED, FourIsland_House2_EventScript_QuitBrag
	end

FourIsland_House2_EventScript_ChooseBragHoFLinkWins::
	multichoice 15, 6, MULTI_HOF_VICTORIES_QUIT, FALSE
	switch VAR_RESULT
	case 0, FourIsland_House2_EventScript_BragHoF
	case 1, FourIsland_House2_EventScript_BragLinkWins
	case 2, FourIsland_House2_EventScript_QuitBrag
	case MULTI_B_PRESSED, FourIsland_House2_EventScript_QuitBrag
	end

FourIsland_House2_EventScript_ChooseBragEggsLinkWins::
	multichoice 15, 6, MULTI_EGGS_VICTORIES_QUIT, FALSE
	switch VAR_RESULT
	case 0, FourIsland_House2_EventScript_BragEggs
	case 1, FourIsland_House2_EventScript_BragLinkWins
	case 2, FourIsland_House2_EventScript_QuitBrag
	case MULTI_B_PRESSED, FourIsland_House2_EventScript_QuitBrag
	end

FourIsland_House2_EventScript_ChooseBragHofEggsLinkWins::
	multichoice 15, 5, MULTI_HOF_EGGS_VICTORIES_QUIT, FALSE
	switch VAR_RESULT
	case 0, FourIsland_House2_EventScript_BragHoF
	case 1, FourIsland_House2_EventScript_BragEggs
	case 2, FourIsland_House2_EventScript_BragLinkWins
	case 3, FourIsland_House2_EventScript_QuitBrag
	case MULTI_B_PRESSED, FourIsland_House2_EventScript_QuitBrag
	end

FourIsland_House2_EventScript_StickerManNothingToBrag::
	msgbox FourIsland_House2_Text_GiveYouStickerIfYouBrag
	release
	end

FourIsland_House2_EventScript_BragHoF::
	goto_if_le VAR_0x8004, 39, FourIsland_House2_EventScript_BragHoFLowest
	goto_if_le VAR_0x8004, 99, FourIsland_House2_EventScript_BragHoFLow
	goto_if_le VAR_0x8004, 199, FourIsland_House2_EventScript_BragHoFHigh
	goto_if_ge VAR_0x8004, 200, FourIsland_House2_EventScript_BragHoFHighest
	end

FourIsland_House2_EventScript_BragHoFLowest::
	goto_if_eq VAR_HOF_BRAG_STATE, 1, FourIsland_House2_EventScript_AlreadyBraggedHoF
	setvar VAR_HOF_BRAG_STATE, 1
	msgbox FourIsland_House2_Text_WowHoFLowest
	goto FourIsland_House2_EventScript_BraggedHoF
	end

FourIsland_House2_EventScript_BragHoFLow::
	goto_if_eq VAR_HOF_BRAG_STATE, 2, FourIsland_House2_EventScript_AlreadyBraggedHoF
	setvar VAR_HOF_BRAG_STATE, 2
	msgbox FourIsland_House2_Text_WowHoFLow
	goto FourIsland_House2_EventScript_BraggedHoF
	end

FourIsland_House2_EventScript_BragHoFHigh::
	goto_if_eq VAR_HOF_BRAG_STATE, 3, FourIsland_House2_EventScript_AlreadyBraggedHoF
	setvar VAR_HOF_BRAG_STATE, 3
	msgbox FourIsland_House2_Text_WowHoFHigh
	goto FourIsland_House2_EventScript_BraggedHoF
	end

FourIsland_House2_EventScript_BragHoFHighest::
	goto_if_eq VAR_HOF_BRAG_STATE, 4, FourIsland_House2_EventScript_AlreadyBraggedHoFMax
	setvar VAR_HOF_BRAG_STATE, 4
	msgbox FourIsland_House2_Text_WowHoFHighest
	goto FourIsland_House2_EventScript_BraggedHoF
	end

FourIsland_House2_EventScript_AlreadyBraggedHoF::
	msgbox FourIsland_House2_Text_ComeBackWithBetterStoryHoF
	release
	end

FourIsland_House2_EventScript_AlreadyBraggedHoFMax::
	msgbox FourIsland_House2_Text_LivingLegendHoF
	release
	end

FourIsland_House2_EventScript_BraggedHoF::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_LEVEL_UP
	message FourIsland_House2_Text_HoFStickerApplied
	waitmessage
	waitfanfare
	delay 90
	release
	end

FourIsland_House2_EventScript_BragEggs::
	goto_if_le VAR_0x8005, 99, FourIsland_House2_EventScript_BragEggsLowest
	goto_if_le VAR_0x8005, 199, FourIsland_House2_EventScript_BragEggsLow
	goto_if_le VAR_0x8005, 299, FourIsland_House2_EventScript_BragEggsHigh
	goto_if_ge VAR_0x8005, 300, FourIsland_House2_EventScript_BragEggsHighest
	end

FourIsland_House2_EventScript_BragEggsLowest::
	goto_if_eq VAR_EGG_BRAG_STATE, 1, FourIsland_House2_EventScript_AlreadyBraggedEggs
	setvar VAR_EGG_BRAG_STATE, 1
	msgbox FourIsland_House2_Text_WowEggsLowest
	goto FourIsland_House2_EventScript_BraggedEggs
	end

FourIsland_House2_EventScript_BragEggsLow::
	goto_if_eq VAR_EGG_BRAG_STATE, 2, FourIsland_House2_EventScript_AlreadyBraggedEggs
	setvar VAR_EGG_BRAG_STATE, 2
	msgbox FourIsland_House2_Text_WowEggsLow
	goto FourIsland_House2_EventScript_BraggedEggs
	end

FourIsland_House2_EventScript_BragEggsHigh::
	goto_if_eq VAR_EGG_BRAG_STATE, 3, FourIsland_House2_EventScript_AlreadyBraggedEggs
	setvar VAR_EGG_BRAG_STATE, 3
	msgbox FourIsland_House2_Text_WowEggsHigh
	goto FourIsland_House2_EventScript_BraggedEggs
	end

FourIsland_House2_EventScript_BragEggsHighest::
	goto_if_eq VAR_EGG_BRAG_STATE, 4, FourIsland_House2_EventScript_AlreadyBraggedEggsMax
	setvar VAR_EGG_BRAG_STATE, 4
	msgbox FourIsland_House2_Text_WowEggsHighest
	goto FourIsland_House2_EventScript_BraggedEggs
	end

FourIsland_House2_EventScript_AlreadyBraggedEggs::
	msgbox FourIsland_House2_Text_ComeBackWithBetterStoryEggs
	release
	end

FourIsland_House2_EventScript_AlreadyBraggedEggsMax::
	msgbox FourIsland_House2_Text_LivingLegendEggs
	release
	end

FourIsland_House2_EventScript_BraggedEggs::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_LEVEL_UP
	message FourIsland_House2_Text_EggStickerApplied
	waitmessage
	waitfanfare
	delay 90
	release
	end

FourIsland_House2_EventScript_BragLinkWins::
	goto_if_le VAR_0x8006, 19, FourIsland_House2_EventScript_BragLinkWinsLowest
	goto_if_le VAR_0x8006, 49, FourIsland_House2_EventScript_BragLinkWinsLow
	goto_if_le VAR_0x8006, 99, FourIsland_House2_EventScript_BragLinkWinsHigh
	goto_if_ge VAR_0x8006, 100, FourIsland_House2_EventScript_BragLinkWinsHighest
	end

FourIsland_House2_EventScript_BragLinkWinsLowest::
	goto_if_eq VAR_LINK_WIN_BRAG_STATE, 1, FourIsland_House2_EventScript_AlreadyBraggedLinkWins
	setvar VAR_LINK_WIN_BRAG_STATE, 1
	msgbox FourIsland_House2_Text_WowLinkWinsLowest
	goto FourIsland_House2_EventScript_BraggedLinkWins
	end

FourIsland_House2_EventScript_BragLinkWinsLow::
	goto_if_eq VAR_LINK_WIN_BRAG_STATE, 2, FourIsland_House2_EventScript_AlreadyBraggedLinkWins
	setvar VAR_LINK_WIN_BRAG_STATE, 2
	msgbox FourIsland_House2_Text_WowLinkWinsLow
	goto FourIsland_House2_EventScript_BraggedLinkWins
	end

FourIsland_House2_EventScript_BragLinkWinsHigh::
	goto_if_eq VAR_LINK_WIN_BRAG_STATE, 3, FourIsland_House2_EventScript_AlreadyBraggedLinkWins
	setvar VAR_LINK_WIN_BRAG_STATE, 3
	msgbox FourIsland_House2_Text_WowLinkWinsHigh
	goto FourIsland_House2_EventScript_BraggedLinkWins
	end

FourIsland_House2_EventScript_BragLinkWinsHighest::
	goto_if_eq VAR_LINK_WIN_BRAG_STATE, 4, FourIsland_House2_EventScript_AlreadyBraggedLinkWinsMax
	setvar VAR_LINK_WIN_BRAG_STATE, 4
	msgbox FourIsland_House2_Text_WowLinkWinsHighest
	goto FourIsland_House2_EventScript_BraggedLinkWins
	end

FourIsland_House2_EventScript_AlreadyBraggedLinkWins::
	msgbox FourIsland_House2_Text_ComeBackWithBetterStoryLinkWins
	release
	end

FourIsland_House2_EventScript_AlreadyBraggedLinkWinsMax::
	msgbox FourIsland_House2_Text_LivingLegendLinkWins
	release
	end

FourIsland_House2_EventScript_BraggedLinkWins::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	playfanfare MUS_LEVEL_UP
	message FourIsland_House2_Text_VictoryStickerApplied
	waitmessage
	waitfanfare
	delay 90
	release
	end

FourIsland_House2_EventScript_QuitBrag::
	release
	end
