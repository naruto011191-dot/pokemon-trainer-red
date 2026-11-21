GoldenrodCity_RadioTower_4F_MapScripts::
	.byte 0

GoldenrodCity_RadioTower_4F4_EventScript_Fisher::
	lock
	faceplayer
	msgbox GoldenrodCity_RadioTower_4F4_Text_Fisher, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodCity_RadioTower_4F4_EventScript_Meowth::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MEOWTH, CRY_MODE_NORMAL
	msgbox GoldenrodCity_RadioTower_4F4_Text_Meowth, MSGBOX_DEFAULT
	waitmoncry
	release
	end

GoldenrodCity_RadioTower_4F4_Text_Fisher:
	.string "I listened to the radio while I was\n"
	.string "at the RUINS.\p"
	.string "I heard a strange broadcast there.$"

GoldenrodCity_RadioTower_4F4_Text_Meowth:
	.string "MEOWTH: Meowth…$"

GoldenrodCity_RadioTower_4F4_EventScript_Mary::
	lock
	faceplayer
	goto_if_set FLAG_GOT_GOLDENROD_MARY_GIFT, GoldenrodCity_RadioTower_4F_MaryAfter
	msgbox GoldenrodCity_RadioTower_4F_Text_MaryGift, MSGBOX_DEFAULT
	giveitem ITEM_BRIGHT_POWDER
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_GOLDENROD_MARY_GIFT
	release
	end

GoldenrodCity_RadioTower_4F_MaryAfter::
	msgbox GoldenrodCity_RadioTower_4F_Text_MaryAfter, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_RadioTower_4F_Text_MaryGift:
	.string "MARY: Thanks for listening to\n"
	.string "POKéMON TALK! This is for you.$"

GoldenrodCity_RadioTower_4F_Text_MaryAfter:
	.string "MARY: I hope you'll tune in again!$"
