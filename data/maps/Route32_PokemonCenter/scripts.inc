Route32_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Route32_PokemonCenter_OnTransition
    .byte 0

Route32_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_ROUTE_32_CENTER
    setrespawn HEAL_LOCATION_JOHTO_ROUTE_32
    end

Route32_PokemonCenter_EventScript_FishingGuru::
	msgbox Route32_Pokecenter_Text_FishingGuru, MSGBOX_NPC
	end

Route32_Pokecenter_Text_FishingGuru:
	.string "This is a great fishing spot.\p"
	.string "If you need a ROD, ask the FISHING\nGURU in VERMILION CITY.$"

Route32_PokemonCenter_EventScript_Lass::
	lock
	faceplayer
	msgbox Route32_Pokecenter_Text_CooltrainerF, MSGBOX_DEFAULT
	closemessage
	release
	end

Route32_Pokecenter_Text_CooltrainerF:
	.string "What should I make my POKéMON hold?\p"
	.string "Maybe an item that increases\n"
	.string "ATTACK power…$"
