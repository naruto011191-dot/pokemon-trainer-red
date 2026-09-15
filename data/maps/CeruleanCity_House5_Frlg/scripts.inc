CeruleanCity_House5_Frlg_MapScripts::
	.byte 0

CeruleanCity_House5_EventScript_BerryPowderMan::
	lock
	faceplayer
	goto_if_set FLAG_GOT_POWDER_JAR, CeruleanCity_House5_EventScript_AskToExchangePowder
	msgbox CeruleanCity_House1_Text_AnyInterestInBerries, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CeruleanCity_House5_EventScript_NoInterestInBerries
	goto_if_unset FLAG_SYS_GOT_BERRY_POUCH, CeruleanCity_House5_EventScript_NoBerries
	msgbox CeruleanCity_House1_Text_HaveJustTheThing
	setflag FLAG_GOT_POWDER_JAR
	giveitem ITEM_POWDER_JAR
	goto_if_eq VAR_RESULT, FALSE, EventScript_BagIsFull
	msgbox CeruleanCity_House1_Text_GoCrushBerriesAtDirectCorner
	release
	end

CeruleanCity_House5_EventScript_NoBerries::
	msgbox CeruleanCity_House1_Text_WhyMustYouLieNoBerries
	release
	end

CeruleanCity_House5_EventScript_NoInterestInBerries::
	msgbox CeruleanCity_House1_Text_TakeInterestInAllSortsOfThings
	release
	end

CeruleanCity_House5_EventScript_AskToExchangePowder::
	special DisplayBerryPowderVendorMenu
	msgbox CeruleanCity_House1_Text_HaveYouBroughtBerryPowder
	goto CeruleanCity_House5_EventScript_ChooseExchangeItem
	end

CeruleanCity_House5_EventScript_ChooseExchangeItem::
	message CeruleanCity_House5_Text_ExchangeWithWhat
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_BERRY_POWDER_VENDOR
	special ShowScrollableMultichoice
	switch VAR_RESULT
	case 0, CeruleanCity_House5_EventScript_EnergyPowder
	case 1, CeruleanCity_House5_EventScript_EnergyRoot
	case 2, CeruleanCity_House5_EventScript_HealPowder
	case 3, CeruleanCity_House5_EventScript_RevivalHerb
	case 4, CeruleanCity_House5_EventScript_Protein
	case 5, CeruleanCity_House5_EventScript_Iron
	case 6, CeruleanCity_House5_EventScript_Carbos
	case 7, CeruleanCity_House5_EventScript_Calcium
	case 8, CeruleanCity_House5_EventScript_Zinc
	case 9, CeruleanCity_House5_EventScript_HPUp
	case 10, CeruleanCity_House5_EventScript_PPUp
	case 11, CeruleanCity_House5_EventScript_ExitMenu
	case 127, CeruleanCity_House5_EventScript_ExitMenu
	end

CeruleanCity_House5_EventScript_EnergyPowder::
	bufferitemname STR_VAR_1, ITEM_ENERGY_POWDER
	setvar VAR_0x8008, ITEM_ENERGY_POWDER
	setvar VAR_0x8009, 50
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_EnergyRoot::
	bufferitemname STR_VAR_1, ITEM_ENERGY_ROOT
	setvar VAR_0x8008, ITEM_ENERGY_ROOT
	setvar VAR_0x8009, 80
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_HealPowder::
	bufferitemname STR_VAR_1, ITEM_HEAL_POWDER
	setvar VAR_0x8008, ITEM_HEAL_POWDER
	setvar VAR_0x8009, 50
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_RevivalHerb::
	bufferitemname STR_VAR_1, ITEM_REVIVAL_HERB
	setvar VAR_0x8008, ITEM_REVIVAL_HERB
	setvar VAR_0x8009, 300
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_Protein::
	bufferitemname STR_VAR_1, ITEM_PROTEIN
	setvar VAR_0x8008, ITEM_PROTEIN
	setvar VAR_0x8009, 1000
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_Iron::
	bufferitemname STR_VAR_1, ITEM_IRON
	setvar VAR_0x8008, ITEM_IRON
	setvar VAR_0x8009, 1000
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_Carbos::
	bufferitemname STR_VAR_1, ITEM_CARBOS
	setvar VAR_0x8008, ITEM_CARBOS
	setvar VAR_0x8009, 1000
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_Calcium::
	bufferitemname STR_VAR_1, ITEM_CALCIUM
	setvar VAR_0x8008, ITEM_CALCIUM
	setvar VAR_0x8009, 1000
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_Zinc::
	bufferitemname STR_VAR_1, ITEM_ZINC
	setvar VAR_0x8008, ITEM_ZINC
	setvar VAR_0x8009, 1000
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_HPUp::
	bufferitemname STR_VAR_1, ITEM_HP_UP
	setvar VAR_0x8008, ITEM_HP_UP
	setvar VAR_0x8009, 1000
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_PPUp::
	bufferitemname STR_VAR_1, ITEM_PP_UP
	setvar VAR_0x8008, ITEM_PP_UP
	setvar VAR_0x8009, 3000
	goto CeruleanCity_House5_EventScript_ExchangePowderForItem
	end

CeruleanCity_House5_EventScript_ExitMenu::
	msgbox CeruleanCity_House1_Text_SeeMeIfYoudLikeToTradePowder
	special RemoveBerryPowderVendorMenu
	release
	end

CeruleanCity_House5_EventScript_ExchangePowderForItem::
	msgbox CeruleanCity_House1_Text_YoullExchangeBerryPowderForItem, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CeruleanCity_House5_EventScript_ChooseExchangeItem
	copyvar VAR_0x8004, VAR_0x8009
	specialvar VAR_RESULT, HasEnoughBerryPowder
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_House5_EventScript_NotEnoughBerryPowder
	giveitem VAR_0x8008
	goto_if_eq VAR_RESULT, FALSE, CeruleanCity_House5_EventScript_BagIsFull
	copyvar VAR_0x8004, VAR_0x8009
	special TakeBerryPowder
	special PrintPlayerBerryPowderAmount
	msgbox CeruleanCity_House1_Text_TradeMoreBerryPowder, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CeruleanCity_House5_EventScript_ChooseExchangeItem
	msgbox CeruleanCity_House1_Text_HopeToSeeYouAgain
	special RemoveBerryPowderVendorMenu
	release
	end

CeruleanCity_House5_EventScript_BagIsFull::
	msgbox gText_TheBagIsFull
	special RemoveBerryPowderVendorMenu
	release
	end

CeruleanCity_House5_EventScript_NotEnoughBerryPowder::
	msgbox CeruleanCity_House1_Text_DontHaveEnoughBerryPowder
	goto CeruleanCity_House5_EventScript_ChooseExchangeItem
	end

CeruleanCity_House5_EventScript_BerryCrushRankings::
	lockall
	special ShowBerryCrushRankings
	releaseall
	end

CeruleanCity_House1_Text_AnyInterestInBerries::
	.string "I concoct a variety of medicine\n"
	.string "from BERRY POWDER.\p"
	.string "Using good BERRY POWDER, I can\n"
	.string "make any kind of medicine.\p"
	.string "Now tell me, have you any interest\n"
	.string "in BERRIES?$"

CeruleanCity_House1_Text_HaveJustTheThing::
	.string "Ah, good! For you, then, I have\n"
	.string "just the thing.$"

CeruleanCity_House1_Text_GoCrushBerriesAtDirectCorner::
	.string "There's something new on the second\n"
	.string "floor of POKéMON CENTERS, at the\l"
	.string "DIRECT CORNER.\p"
	.string "They installed a Wireless Adapter\n"
	.string "machine for crushing BERRIES.\p"
	.string "This is where you come in.\p"
	.string "I have a favor to ask, one that\n"
	.string "I can entrust only to you.\p"
	.string "Could you make BERRY POWDER for\n"
	.string "me using that machine?\p"
	.string "Don't forget, the machine is at the\n"
	.string "DIRECT CORNER of POKéMON CENTERS.\p"
	.string "I'll concoct medicine for you if\n"
	.string "you bring me some BERRY POWDER.\p"
	.string "Don't forget, crush BERRIES into\n"
	.string "BERRY POWDER and bring it to me.$"

CeruleanCity_House1_Text_WhyMustYouLieNoBerries::
	.string "Why must you lie to me?\p"
	.string "How many BERRIES do you have?\n"
	.string "Not a one!$"

CeruleanCity_House1_Text_TakeInterestInAllSortsOfThings::
	.string "You have no interest in BERRIES?\p"
	.string "Young one, it's important to take an\n"
	.string "interest in all sorts of things.$"

CeruleanCity_House1_Text_HaveYouBroughtBerryPowder::
	.string "Er-hem! Have you brought me some\n"
	.string "BERRY POWDER?$"

CeruleanCity_House5_Text_ExchangeWithWhat::
	.string "With what would you like to \n"
	.string "exchange it?$"

CeruleanCity_House1_Text_YoullExchangeBerryPowderForItem::
	.string "Fine, you'll exchange your BERRY\n"
	.string "POWDER for one {STR_VAR_1}?$"

CeruleanCity_House1_Text_DontHaveEnoughBerryPowder::
	.string "Hm? You don't have enough\n"
	.string "BERRY POWDER.$"

CeruleanCity_House1_Text_TradeMoreBerryPowder::
	.string "This is fine BERRY POWDER indeed.\n"
	.string "It will make excellent medicine.\p"
	.string "Would you like to trade more BERRY\n"
	.string "POWDER for something else?$"

CeruleanCity_House1_Text_HopeToSeeYouAgain::
	.string "That's fine, then.\n"
	.string "I'll hope to see you back again.$"

CeruleanCity_House1_Text_SeeMeIfYoudLikeToTradePowder::
	.string "Come see me if you'd like to trade\n"
	.string "your BERRY POWDER.$"

CeruleanCity_House5_EventScript_BerryShop::
        lock
        faceplayer
        message gText_HowMayIServeYou
        waitmessage
        pokemart CeruleanCity_House5_Berries
        msgbox gText_PleaseComeAgain
        release
        end

        .align 2
CeruleanCity_House5_Berries::
        .2byte ITEM_CHERI_BERRY
        .2byte ITEM_CHESTO_BERRY
        .2byte ITEM_PECHA_BERRY
        .2byte ITEM_RAWST_BERRY
        .2byte ITEM_ASPEAR_BERRY
        .2byte ITEM_LEPPA_BERRY
        .2byte ITEM_ORAN_BERRY
        .2byte ITEM_PERSIM_BERRY
        .2byte ITEM_LUM_BERRY
        .2byte ITEM_SITRUS_BERRY
        .2byte ITEM_FIGY_BERRY
        .2byte ITEM_WIKI_BERRY
        .2byte ITEM_MAGO_BERRY
        .2byte ITEM_AGUAV_BERRY
        .2byte ITEM_IAPAPA_BERRY
        .2byte ITEM_POMEG_BERRY
        .2byte ITEM_KELPSY_BERRY
        .2byte ITEM_QUALOT_BERRY
        .2byte ITEM_HONDEW_BERRY
        .2byte ITEM_GREPA_BERRY
        .2byte ITEM_TAMATO_BERRY
        .2byte ITEM_CORNN_BERRY
        .2byte ITEM_CHILAN_BERRY
        .2byte ITEM_OCCA_BERRY
        .2byte ITEM_PASSHO_BERRY
        .2byte ITEM_WACAN_BERRY
        .2byte ITEM_RINDO_BERRY
        .2byte ITEM_YACHE_BERRY
        .2byte ITEM_CHOPLE_BERRY
        .2byte ITEM_KEBIA_BERRY
        .2byte ITEM_SHUCA_BERRY
        .2byte ITEM_COBA_BERRY
        .2byte ITEM_PAYAPA_BERRY
        .2byte ITEM_TANGA_BERRY
        .2byte ITEM_CHARTI_BERRY
        .2byte ITEM_KASIB_BERRY
        .2byte ITEM_HABAN_BERRY
        .2byte ITEM_COLBUR_BERRY
        .2byte ITEM_BABIRI_BERRY
        .2byte ITEM_ROSELI_BERRY
        .2byte ITEM_LIECHI_BERRY
        .2byte ITEM_GANLON_BERRY
        .2byte ITEM_SALAC_BERRY
        .2byte ITEM_PETAYA_BERRY
        .2byte ITEM_APICOT_BERRY
        .2byte ITEM_LANSAT_BERRY
        .2byte ITEM_STARF_BERRY
        .2byte ITEM_ENIGMA_BERRY
        .2byte ITEM_MICLE_BERRY
        .2byte ITEM_CUSTAP_BERRY
        .2byte ITEM_JABOCA_BERRY
        .2byte ITEM_ROWAP_BERRY
        .2byte ITEM_KEE_BERRY
        .2byte ITEM_MARANGA_BERRY
        .2byte ITEM_NONE

