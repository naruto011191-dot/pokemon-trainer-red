@ Johto V4: NewBarkTown, geografia; nessuna storia o NPC
NewBarkTown_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, NewBarkTown_OnTransition
    map_script MAP_SCRIPT_ON_LOAD, NewBarkTown_UpdateRearLabDoor
    .byte 0

NewBarkTown_OnTransition:
    setflag FLAG_VISITED_JOHTO_NEW_BARK_TOWN
    end

NewBarkTown_UpdateRearLabDoor:
    goto_if_set FLAG_ELM_REAR_LAB_OPEN, NewBarkTown_OpenRearLabDoor
    setmetatile 12, 7, 0x2BF, TRUE
    end

NewBarkTown_OpenRearLabDoor:
    setmetatile 12, 7, 0x2BD, TRUE
    end
