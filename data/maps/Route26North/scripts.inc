Route26North_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Route26North_OnTransition
    .byte 0

Route26North_OnTransition:
    setflag FLAG_VISITED_JOHTO_ROUTE_26_NORTH
    gettimeofday
    goto_if_eq VAR_0x8000, TIME_NIGHT, Route26North_ShowNightPokemon
    clearflag FLAG_TEMP_1F
    setflag FLAG_TEMP_1E
    end

Route26North_ShowNightPokemon:
    clearflag FLAG_TEMP_1E
    setflag FLAG_TEMP_1F
    end
