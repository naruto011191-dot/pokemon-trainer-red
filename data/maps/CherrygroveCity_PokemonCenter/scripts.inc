@ Johto V4: CherrygroveCity_PokemonCenter, geografia; nessuna storia o NPC
CherrygroveCity_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, CherrygroveCity_PokemonCenter_OnTransition
    .byte 0

CherrygroveCity_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_CHERRYGROVE_CITY_CENTER
    setrespawn HEAL_LOCATION_JOHTO_CHERRYGROVE_CITY
    end
