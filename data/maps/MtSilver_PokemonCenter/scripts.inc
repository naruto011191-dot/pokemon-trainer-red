@ Johto V4: MtSilver_PokemonCenter, geografia; nessuna storia o NPC
MtSilver_PokemonCenter_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, MtSilver_PokemonCenter_OnTransition
    .byte 0

MtSilver_PokemonCenter_OnTransition::
    setflag FLAG_VISITED_JOHTO_MT_SILVER_CENTER
    setrespawn HEAL_LOCATION_JOHTO_MT_SILVER
    end
