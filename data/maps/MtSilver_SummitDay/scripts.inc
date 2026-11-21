MtSilver_SummitDay_MapScripts::
	.byte 0

MtSilver_SummitDay_EventScript_Steven::
	cleartrainerflag TRAINER_MT_SILVER_STEVEN
	trainerbattle_single TRAINER_MT_SILVER_STEVEN, MtSilver_SummitDay_Text_StevenSeen, MtSilver_SummitDay_Text_StevenBeaten
	msgbox MtSilver_SummitDay_Text_StevenAfter, MSGBOX_AUTOCLOSE
	end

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
