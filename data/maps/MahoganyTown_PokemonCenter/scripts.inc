@ Johto V4: MahoganyTown_PokemonCenter, geografia; nessuna storia o NPC
MahoganyTown_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, MahoganyTown_PokemonCenter_OnTransition
    .byte 0

MahoganyTown_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_MAHOGANY_TOWN_CENTER
    setrespawn HEAL_LOCATION_JOHTO_MAHOGANY_TOWN
    end
