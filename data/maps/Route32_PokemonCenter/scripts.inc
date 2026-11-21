@ Johto V4: Route32_PokemonCenter, geografia; nessuna storia o NPC
Route32_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Route32_PokemonCenter_OnTransition
    .byte 0

Route32_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_ROUTE_32_CENTER
    setrespawn HEAL_LOCATION_JOHTO_ROUTE_32
    end
