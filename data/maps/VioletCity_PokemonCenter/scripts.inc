@ Johto V4: VioletCity_PokemonCenter, geografia; nessuna storia o NPC
VioletCity_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, VioletCity_PokemonCenter_OnTransition
    .byte 0

VioletCity_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_VIOLET_CITY_CENTER
    setrespawn HEAL_LOCATION_JOHTO_VIOLET_CITY
    end
