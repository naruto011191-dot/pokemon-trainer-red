IcePath_B3F_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, IcePath_B3F_UpdateDayNight
    .byte 0

IcePath_B3F_UpdateDayNight:
    gettimeofday
    goto_if_eq VAR_0x8000, TIME_NIGHT, IcePath_B3F_ShowDelibird
    clearflag FLAG_TEMP_1F
    setflag FLAG_TEMP_1E
    end

IcePath_B3F_ShowDelibird:
    clearflag FLAG_TEMP_1E
    setflag FLAG_TEMP_1F
    end

IcePath_B3F_EventScript_Swinub::
    lockall
    faceplayer
    playmoncry SPECIES_SWINUB, CRY_MODE_NORMAL
    msgbox IcePath_B3F_Text_Swinub, MSGBOX_DEFAULT
    goto IcePath_B3F_EventScript_IcyWind

IcePath_B3F_EventScript_Delibird::
    lockall
    faceplayer
    playmoncry SPECIES_DELIBIRD, CRY_MODE_NORMAL
    msgbox IcePath_B3F_Text_Delibird, MSGBOX_DEFAULT
    goto IcePath_B3F_EventScript_IcyWind

IcePath_B3F_EventScript_IcyWind:
    closemessage
    waitmoncry
    call_if_eq VAR_FACING, DIR_SOUTH, IcePath_B3F_EventScript_BlowUp
    call_if_eq VAR_FACING, DIR_EAST, IcePath_B3F_EventScript_BlowLeft
    releaseall
    end

IcePath_B3F_EventScript_BlowUp:
    playse SE_M_BLIZZARD
    applymovement VAR_LAST_TALKED, IcePath_B3F_Movement_JumpUp
    applymovement OBJ_EVENT_ID_PLAYER, IcePath_B3F_Movement_BlownUp
    waitmovement OBJ_EVENT_ID_PLAYER
    return

IcePath_B3F_EventScript_BlowLeft:
    playse SE_M_BLIZZARD
    applymovement VAR_LAST_TALKED, IcePath_B3F_Movement_JumpLeft
    applymovement OBJ_EVENT_ID_PLAYER, IcePath_B3F_Movement_BlownLeft
    waitmovement OBJ_EVENT_ID_PLAYER
    return

IcePath_B3F_Movement_JumpUp:
    jump_in_place_up
    step_end

IcePath_B3F_Movement_JumpLeft:
    jump_in_place_left
    step_end

IcePath_B3F_Movement_BlownUp:
    lock_facing_direction
    walk_up
    walk_up
    unlock_facing_direction
    step_end

IcePath_B3F_Movement_BlownLeft:
    lock_facing_direction
    walk_left
    walk_left
    unlock_facing_direction
    step_end
