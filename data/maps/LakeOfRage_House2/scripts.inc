LakeOfRage_House2_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, LakeOfRage_OnLoad
	.byte 0

LakeOfRage_House2_EventScript_MagikarpBuyer::
	lock
	faceplayer
	goto_if_unset FLAG_HIDE_LAKE_OF_RAGE_DONDOZO, LakeOfRage_House2_EventScript_BuyerBeforeDondozo
	msgbox LakeOfRage_House2_Text_BuyMagikarp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LakeOfRage_House2_EventScript_BuyerDone
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, LakeOfRage_House2_EventScript_BuyerDone
	specialvar VAR_RESULT, SellLakeOfRageMagikarp
	switch VAR_RESULT
	case 1, LakeOfRage_House2_EventScript_BuyerWrongSpecies
	case 2, LakeOfRage_House2_EventScript_BuyerPaid
	case 3, LakeOfRage_House2_EventScript_BuyerPaidLarge
	case 4, LakeOfRage_House2_EventScript_BuyerLastMon
	case 5, LakeOfRage_House2_EventScript_BuyerWalletFull
	goto LakeOfRage_House2_EventScript_BuyerDone

LakeOfRage_House2_EventScript_BuyerBeforeDondozo:
	msgbox LakeOfRage_House2_Text_LakeHistory, MSGBOX_DEFAULT
	goto LakeOfRage_House2_EventScript_BuyerDone

LakeOfRage_House2_EventScript_BuyerWrongSpecies:
	msgbox LakeOfRage_House2_Text_BuyerWrongSpecies, MSGBOX_DEFAULT
	goto LakeOfRage_House2_EventScript_BuyerDone

LakeOfRage_House2_EventScript_BuyerPaid:
	playse SE_SHOP
	msgbox LakeOfRage_House2_Text_BuyerPaid, MSGBOX_DEFAULT
	goto LakeOfRage_House2_EventScript_BuyerDone

LakeOfRage_House2_EventScript_BuyerPaidLarge:
	playse SE_SHOP
	msgbox LakeOfRage_House2_Text_BuyerPaidLarge, MSGBOX_DEFAULT
	goto LakeOfRage_House2_EventScript_BuyerDone

LakeOfRage_House2_EventScript_BuyerLastMon:
	msgbox LakeOfRage_House2_Text_BuyerLastMon, MSGBOX_DEFAULT
	goto LakeOfRage_House2_EventScript_BuyerDone

LakeOfRage_House2_EventScript_BuyerWalletFull:
	msgbox LakeOfRage_House2_Text_BuyerWalletFull, MSGBOX_DEFAULT

LakeOfRage_House2_EventScript_BuyerDone:
	closemessage
	release
	end

LakeOfRage_House2_Text_LakeHistory:
	.string "They say rampaging GYARADOS\n"
	.string "carved out this lake long ago.\p"
	.string "Now folks are talking about a\n"
	.string "shiny DONDOZO out there.$"

LakeOfRage_House2_Text_BuyMagikarp:
	.string "I buy MAGIKARP for ¥2,000.\n"
	.string "A huge one is worth ¥100,000!\p"
	.string "I'll keep the MAGIKARP and any\n"
	.string "item it's holding. Sell me one?$"

LakeOfRage_House2_Text_BuyerWrongSpecies:
	.string "I'm only buying MAGIKARP.$"

LakeOfRage_House2_Text_BuyerPaid:
	.string "Here's ¥2,000 for your MAGIKARP!$"

LakeOfRage_House2_Text_BuyerPaidLarge:
	.string "That's a huge MAGIKARP!\n"
	.string "Here's ¥100,000.$"

LakeOfRage_House2_Text_BuyerLastMon:
	.string "You need a POKéMON that can still\n"
	.string "battle. Keep that MAGIKARP.$"

LakeOfRage_House2_Text_BuyerWalletFull:
	.string "You'd need more room for the\n"
	.string "money before I can buy it.$"
