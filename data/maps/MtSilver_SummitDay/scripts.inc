MtSilver_SummitDay_MapScripts::
	.byte 0

MtSilver_SummitDay_EventScript_Steven::
	goto_if_set FLAG_RECEIVED_OLD_SEA_MAP, MtSilver_SummitDay_EventScript_StevenRematch
	goto_if_defeated TRAINER_MT_SILVER_STEVEN, MtSilver_SummitDay_EventScript_OldSeaMap
	trainerbattle_single TRAINER_MT_SILVER_STEVEN, MtSilver_SummitDay_Text_StevenSeen, MtSilver_SummitDay_Text_StevenBeaten, MtSilver_SummitDay_EventScript_StevenFirstVictory
	release
	end

MtSilver_SummitDay_EventScript_StevenRematch:
	cleartrainerflag TRAINER_MT_SILVER_STEVEN
	trainerbattle_single TRAINER_MT_SILVER_STEVEN, MtSilver_SummitDay_Text_StevenRematch, MtSilver_SummitDay_Text_StevenBeaten, MtSilver_SummitDay_EventScript_StevenEnd
MtSilver_SummitDay_EventScript_StevenEnd:
	release
	end

MtSilver_SummitDay_EventScript_StevenFirstVictory:
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, MtSilver_SummitDay_EventScript_StevenEnd
MtSilver_SummitDay_EventScript_OldSeaMap:
	lock
	faceplayer
	checkitem ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, TRUE, MtSilver_SummitDay_EventScript_MarkOldSeaMapReceived
	checkitemspace ITEM_OLD_SEA_MAP, 1
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox MtSilver_SummitDay_Text_OldSeaMap
	additem ITEM_OLD_SEA_MAP
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgreceiveditem MtSilver_SummitDay_Text_ReceivedOldSeaMap, ITEM_OLD_SEA_MAP, 1, MUS_RG_OBTAIN_KEY_ITEM
MtSilver_SummitDay_EventScript_MarkOldSeaMapReceived:
	setflag FLAG_RECEIVED_OLD_SEA_MAP
	msgbox MtSilver_SummitDay_Text_StevenAfter
	release
	end

MtSilver_SummitDay_Text_OldSeaMap:
	.string "Impressive. Here, I think you've\n"
	.string "earned this.$"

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
	.string "That was a great battle. I'm ready\n"
	.string "for a rematch whenever you are.$"

MtSilver_SummitDay_Text_StevenRematch:
	.string "Ready for another battle?$"
