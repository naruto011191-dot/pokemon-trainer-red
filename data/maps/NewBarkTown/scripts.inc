@ Johto V4: NewBarkTown, geografia; nessuna storia o NPC
NewBarkTown_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, NewBarkTown_OnTransition
    .byte 0

NewBarkTown_OnTransition:
    setflag FLAG_VISITED_JOHTO_NEW_BARK_TOWN
    end
