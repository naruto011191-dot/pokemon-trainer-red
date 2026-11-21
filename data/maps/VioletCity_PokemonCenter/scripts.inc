VioletCity_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, VioletCity_PokemonCenter_OnTransition
    .byte 0

VioletCity_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_VIOLET_CITY_CENTER
    setrespawn HEAL_LOCATION_JOHTO_VIOLET_CITY
    end

VioletCity_PokemonCenter_EventScript_Man::
	lock
	faceplayer
	msgbox VioletCity_PokeCenter_Text_Youngster, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_PokeCenter_Text_Youngster:
	.string "POKéMON are smart. They won't\n"
	.string "obey a trainer they don't respect.\p"
	.string "Without the right GYM BADGES,\n"
	.string "they will just do as they please.$"

VioletCity_PokemonCenter_EVentScript_Kid::
	lock
	faceplayer
	msgbox VioletCity_PokeCenter_Text_GameboyKid, MSGBOX_DEFAULT
	closemessage
	release
	end

VioletCity_PokeCenter_Text_GameboyKid:
	.string "A guy named BILL made the\n"
	.string "POKéMON PC storage system.$"
