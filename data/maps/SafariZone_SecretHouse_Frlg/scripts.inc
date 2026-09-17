SafariZone_SecretHouse_Frlg_MapScripts::
	.byte 0

SafariZone_SecretHouse_EventScript_Attendant::
	lock
	faceplayer
	goto_if_set FLAG_GOT_HM03, SafariZone_SecretHouse_EventScript_ExplainSurf
	msgbox SafariZone_SecretHouse_Text_CongratsYouveWon
	checkitemspace ITEM_RUSTED_SHIELD
	goto_if_eq VAR_RESULT, FALSE, SafariZone_SecretHouse_EventScript_NoRoomForHM03
	giveitem_msg SafariZone_SecretHouse_Text_ReceivedHM03FromAttendant, ITEM_RUSTED_SHIELD
	msgbox SafariZone_SecretHouse_Text_ExplainSurf
	setflag FLAG_GOT_HM03
	release
	end

SafariZone_SecretHouse_EventScript_NoRoomForHM03::
	msgbox SafariZone_SecretHouse_Text_DontHaveRoomForPrize
	release
	end

SafariZone_SecretHouse_EventScript_ExplainSurf::
	msgbox SafariZone_SecretHouse_Text_ExplainSurf
	release
	end

SafariZone_SecretHouse_Text_CongratsYouveWon::
	.string "Ah! Finally!\p"
	.string "You're the first person to reach\n"
	.string "the SECRET HOUSE!\p"
	.string "Although I made a campaign\n"
	.string "for our grand opening,\p"
	.string "I was getting worried that no one\n"
	.string "would win our campaign prize.\p"
	.string "Congratulations!\n"
	.string "You have won!$"

SafariZone_SecretHouse_Text_ReceivedHM03FromAttendant::
        .string "{PLAYER} received the RUSTED SHIELD\n"
        .string "from the attendant!$"
SafariZone_SecretHouse_Text_ExplainSurf::
        .string "This ancient SHIELD was discovered\n"
        .string "far from KANTO.\p"
        .string "They say it once belonged to a\n"
        .string "legendary hero.\p"
        .string "You're super lucky for winning such\n"
        .string "a mysterious prize!$"
SafariZone_SecretHouse_Text_DontHaveRoomForPrize::
	.string "You don't have room for this\n"
	.string "fabulous prize!$"

