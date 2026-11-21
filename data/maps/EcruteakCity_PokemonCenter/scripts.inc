@ Johto V4: EcruteakCity_PokemonCenter, geografia; nessuna storia o NPC
EcruteakCity_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCity_PokemonCenter_OnTransition
    .byte 0

EcruteakCity_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_ECRUTEAK_CITY_CENTER
    setrespawn HEAL_LOCATION_JOHTO_ECRUTEAK_CITY
    end
