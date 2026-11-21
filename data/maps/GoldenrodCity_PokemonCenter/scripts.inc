@ Johto V4: GoldenrodCity_PokemonCenter, geografia; nessuna storia o NPC
GoldenrodCity_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodCity_PokemonCenter_OnTransition
    .byte 0

GoldenrodCity_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_GOLDENROD_CITY_CENTER
    setrespawn HEAL_LOCATION_JOHTO_GOLDENROD_CITY
    end
