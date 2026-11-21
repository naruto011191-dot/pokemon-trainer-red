@ Johto V4: CianwoodCity, geografia; nessuna storia o NPC
CianwoodCity_MapScripts::
    .byte 0

CianwoodCity_EventScript_Lass::
	msgbox CianwoodCity_Text_Lass, MSGBOX_NPC
	end

CianwoodCity_EventScript_ChucksWife::
	msgbox CianwoodCity_Text_ChucksWife, MSGBOX_NPC
	end

CianwoodCity_EventScript_Krabby::
	lock
	faceplayer
	playmoncry SPECIES_KRABBY, CRY_MODE_NORMAL
	msgbox CianwoodCity_Text_Krabby, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CianwoodCity_Text_Lass:
	.string "CHUCK trains with his FIGHTING\n"
	.string "POKéMON every day.$"

CianwoodCity_Text_ChucksWife:
	.string "My husband CHUCK spends most of\n"
	.string "his day training at the GYM.\p"
	.string "I like to come out here and\n"
	.string "enjoy the sea breeze.$"

CianwoodCity_Text_Krabby:
	.string "KRABBY: Krab! Krab!$"
