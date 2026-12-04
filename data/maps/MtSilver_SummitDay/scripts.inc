MtSilver_SummitDay_MapScripts::
	.byte 0

MtSilver_SummitDay_EventScript_Steven::
	cleartrainerflag TRAINER_MT_SILVER_STEVEN
	trainerbattle_single TRAINER_MT_SILVER_STEVEN, MtSilver_SummitDay_Text_StevenSeen, MtSilver_SummitDay_Text_StevenBeaten
	call_if_unset FLAG_RECEIVED_OLD_SEA_MAP, MtSilver_SummitDay_EventScript_OldSeaMap
	msgbox MtSilver_SummitDay_Text_StevenAfter, MSGBOX_AUTOCLOSE
	end

MtSilver_SummitDay_EventScript_OldSeaMap:
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, Common_EventScript_NopReturn
	checkitem ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, TRUE, MtSilver_SummitDay_EventScript_MarkOldSeaMapReceived
	additem ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
	msgbox MtSilver_SummitDay_Text_OldSeaMap
	msgreceiveditem MtSilver_SummitDay_Text_ReceivedOldSeaMap, ITEM_OLD_SEA_MAP, 1, MUS_RG_OBTAIN_KEY_ITEM
MtSilver_SummitDay_EventScript_MarkOldSeaMapReceived:
	setflag FLAG_RECEIVED_OLD_SEA_MAP
	return

MtSilver_SummitDay_Text_OldSeaMap:
	.string "Here, you've earned this map.\p"
	.string "Show it to the captain of the\n"
	.string "S.S. TIDAL at OLIVINE PORT.$"

MtSilver_SummitDay_Text_ReceivedOldSeaMap:
	.string "{PLAYER} received the OLD SEA MAP!$"

MtSilver_SummitDay_Text_StevenSeen:
	.string "I'm STEVEN. I came to see what\n"
	.string "kind of stone this peak is made of.\p"
	.string "You made it all the way up here.\n"
	.string "I'd like to see how you battle.$"

MtSilver_SummitDay_Text_StevenBeaten:
	.string "You made every move count.$"

MtSilver_SummitDay_Text_StevenAfter:
	.string "I came for the stones, but I'll\n"
	.string "remember our battle most of all.$"
