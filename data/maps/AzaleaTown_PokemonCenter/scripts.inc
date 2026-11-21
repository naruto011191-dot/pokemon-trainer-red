@ Johto V4: AzaleaTown_PokemonCenter, geografia; nessuna storia o NPC
AzaleaTown_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, AzaleaTown_PokemonCenter_OnTransition
    .byte 0

AzaleaTown_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_AZALEA_TOWN_CENTER
    setrespawn HEAL_LOCATION_JOHTO_AZALEA_TOWN
    end

AzaleaPokeCenter_EventScript_PokefanF::
	msgbox AzaleaPokeCenter_EventScript_PokefanF_Text, MSGBOX_NPC
	end

AzaleaPokeCenter_EventScript_PokefanF_Text:
	.string "Trainers once made BALLS from\nhollowed-out BERRIES. KURT still\lmakes them by hand.$"

AzaleaPokeCenter_EventScript_Fisher::
	msgbox AzaleaPokeCenter_EventScript_Fisher_Text, MSGBOX_NPC
	end

AzaleaPokeCenter_EventScript_Fisher_Text:
	.string "BILL built the PC storage system.\nI keep my favorite catches there.$"

AzaleaPokeCenter_EventScript_Gentleman::
	msgbox AzaleaPokeCenter_EventScript_Gentleman_Text, MSGBOX_NPC
	end

AzaleaPokeCenter_EventScript_Gentleman_Text:
	.string "A fainted POKéMON can still use\nan HM move outside of battle.$"

AzaleaPokeCenter_EventScript_Chansey::
	lock
	faceplayer
	playmoncry SPECIES_CHANSEY, CRY_MODE_NORMAL
	msgbox AzaleaPokeCenter_Text_Chansey, MSGBOX_DEFAULT
	waitmoncry
	release
	end

AzaleaPokeCenter_Text_Chansey:
	.string "CHANSEY: Chansey!$"
