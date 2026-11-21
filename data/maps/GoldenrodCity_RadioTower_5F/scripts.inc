GoldenrodCity_RadioTower_5F_MapScripts::
	.byte 0

GoldenrodCity_RadioTower_5F_EventScript_Ben::
	lock
	faceplayer
	msgbox GoldenrodCity_RadioTower_5F_Text_Ben, MSGBOX_DEFAULT
	closemessage
	release
	end

GoldenrodCity_RadioTower_5F_Text_Ben:
	.string "BEN: Do you listen to our music?$"

GoldenrodCity_RadioTower_5F_EventScript_DirectorGift::
	lock
	faceplayer
	goto_if_set FLAG_GOT_GOLDENROD_DIRECTOR_GIFT, GoldenrodCity_RadioTower_5F_DirectorAfter
	msgbox GoldenrodCity_RadioTower_5F_Text_DirectorGift, MSGBOX_DEFAULT
	giveitem ITEM_RARE_CANDY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_GOLDENROD_DIRECTOR_GIFT
	release
	end

GoldenrodCity_RadioTower_5F_DirectorAfter::
	msgbox GoldenrodCity_RadioTower_5F_Text_DirectorAfter, MSGBOX_DEFAULT
	release
	end

GoldenrodCity_RadioTower_5F_Text_DirectorGift:
	.string "I'm the RADIO TOWER DIRECTOR.\p"
	.string "Thank you for visiting!\n"
	.string "Please take this RARE CANDY.$"

GoldenrodCity_RadioTower_5F_Text_DirectorAfter:
	.string "Keep listening to the radio!$"
