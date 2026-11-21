@ Johto V4: BlackthornCity_PokemonCenter, geografia; nessuna storia o NPC
BlackthornCity_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, BlackthornCity_PokemonCenter_OnTransition
    .byte 0

BlackthornCity_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_BLACKTHORN_CITY_CENTER
    setrespawn HEAL_LOCATION_JOHTO_BLACKTHORN_CITY
    end
