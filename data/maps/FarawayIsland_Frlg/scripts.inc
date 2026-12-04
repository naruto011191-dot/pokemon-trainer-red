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
