FarawayIsland_Frlg_MapScripts::
	.byte 0

FarawayIsland_Frlg_EventScript_Sailor::
	lock
	faceplayer
	msgbox FarawayIsland_Frlg_Text_ReturnToOlivine, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FarawayIsland_Frlg_EventScript_Stay
	warp MAP_OLIVINE_CITY_PORT_OUTSIDE, 10, 6
	waitstate
FarawayIsland_Frlg_EventScript_Stay:
	release
	end

FarawayIsland_Frlg_Text_ReturnToOlivine:
	.string "Ready to sail back to\n"
	.string "OLIVINE CITY?$"

FarawayIsland_Frlg_EventScript_FadedSign::
	msgbox FarawayIsland_Frlg_Text_FadedSign, MSGBOX_SIGN
	end

FarawayIsland_Frlg_Text_FadedSign:
	.string "The writing is fading as if it was\n"
	.string "written a long time ago…\p"
	.string "“…ber, 6th day\n"
	.string "If any human…sets foot here…\l"
	.string "again…et it be a kindhearted pers…\l"
	.string "…ith that hope, I depar…”$"
