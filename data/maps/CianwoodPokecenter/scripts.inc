@ Johto V4: CianwoodPokecenter, geografia; nessuna storia o NPC
CianwoodPokecenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, CianwoodPokecenter_OnTransition
    .byte 0

CianwoodPokecenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_CIANWOOD_CITY_CENTER
    setrespawn HEAL_LOCATION_JOHTO_CIANWOOD_CITY
    end

CianwoodPokecenter_EventScript_Chansey::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox CianwoodPokecenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

CianwoodPokecenter_EventScript_Nerd::
	msgbox CianwoodPokecenter_Text_Nerd, MSGBOX_NPC
	end

CianwoodPokecenter_EventScript_Lass::
	msgbox CianwoodPokecenter_Text_Lass, MSGBOX_NPC
	end

CianwoodPokecenter_Text_Chansey:
	.string "CHANSEY: Chansey!$"

CianwoodPokecenter_Text_Nerd:
	.string "I've raised some fine POKéMON.\p"
	.string "I can't wait to show them off in\n"
	.string "my next battle!$"

CianwoodPokecenter_Text_Lass:
	.string "Have you met KIRK? He loves to\n"
	.string "talk about his rare POKéMON.$"
