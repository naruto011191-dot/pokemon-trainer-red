@ Johto V4: NewBarkTown, geografia; nessuna storia o NPC
NewBarkTown_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, NewBarkTown_OnTransition
    map_script MAP_SCRIPT_ON_LOAD, NewBarkTown_OnLoad
    .byte 0

NewBarkTown_OnTransition:
    setflag FLAG_VISITED_JOHTO_NEW_BARK_TOWN
    end

NewBarkTown_OnLoad:
    call NewBarkTown_UpdateHoothootVisibility
    goto NewBarkTown_UpdateRearLabDoor

NewBarkTown_UpdateHoothootVisibility:
    gettimeofday
    goto_if_eq VAR_0x8000, TIME_NIGHT, NewBarkTown_ShowHoothoot
    setflag FLAG_TEMP_1E
    return

NewBarkTown_ShowHoothoot:
    clearflag FLAG_TEMP_1E
    return

NewBarkTown_UpdateRearLabDoor:
    goto_if_set FLAG_ELM_REAR_LAB_OPEN, NewBarkTown_OpenRearLabDoor
    setmetatile 12, 7, 0x2BF, TRUE
    end

NewBarkTown_OpenRearLabDoor:
    setmetatile 12, 7, 0x2BD, TRUE
    end
