Route26North_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Route26North_OnTransition
    .byte 0

Route26North_OnTransition:
    setflag FLAG_VISITED_JOHTO_ROUTE_26_NORTH
    end
