VioletCity_TrainerSchool_MapScripts::
    .byte 0

VioletCity_TrainerSchool_EventScript_Boy1::
	lock
	faceplayer
	msgbox VioletCity_TrainerSchool_Text_GameboyKid1, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_TrainerSchool_EventScript_Boy2::
	lock
	faceplayer
	msgbox VioletCity_TrainerSchool_Text_GameboyKid2, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_TrainerSchool_EventScript_Girl::
	lock
	faceplayer
	msgbox VioletCity_TrainerSchool_Text_Youngster2, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_TrainerSchool_EventScript_Kid::
	lock
	faceplayer
	msgbox VioletCity_TrainerSchool_Text_Youngster1, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_TrainerSchool_EventScript_Teacher::
	lock
	faceplayer
	msgbox VioletCity_TrainerSchool_Text_Teacher, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_TrainerSchool_EventScript_Twin::
	msgbox VioletCity_TrainerSchool_Text_Twin, MSGBOX_NPC
	end

VioletCity_TrainerSchool_Text_GameboyKid1:
	.string "Notable POKéMON available in an\n"
	.string "area can be seen in the overworld!\p"
	.string "But make sure to check routes\n"
	.string "at DAY and NIGHT!$"

VioletCity_TrainerSchool_Text_GameboyKid2:
	.string "KURT in AZALEA TOWN can turn\n"
	.string "BERRIES into special BALLS.$"

VioletCity_TrainerSchool_Text_Youngster2:
	.string "Be aware that your opponents\n"
	.string "now use teams with better type\l"
	.string "coverage, so expect a much\l"
	.string "more challenging journey ahead.$"

VioletCity_TrainerSchool_Text_Youngster1:
	.string "Some POKéMON evolve when they\n"
	.string "level up, and others need a stone\l"
	.string "or a special item.$"

VioletCity_TrainerSchool_Text_Teacher:
	.string "Certain POKéMON start off weak and\n"
	.string "require much more EXP to become\l"
	.string "strong than others do.\p"
	.string "For example, LARVITAR is quite weak\n"
	.string "but will eventually become a\l"
	.string "mighty TYRANITAR, at the cost of\l"
	.string "much EXP.\p"
	.string "Only the most dedicated trainers\n"
	.string "should attempt to train such a\l"
	.string "POKéMON.$"

VioletCity_TrainerSchool_Text_Twin:
	.string "Keep an eye on your whole team.\n"
	.string "A POKéMON that sits out every\l"
	.string "battle may fall behind!$"
