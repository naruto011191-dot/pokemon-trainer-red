IcePath_B1F_MapScripts::
    map_script MAP_SCRIPT_ON_FRAME_TABLE, CaveHole_CheckFallDownHole
    map_script MAP_SCRIPT_ON_TRANSITION, IcePath_B1F_InitCrackedIce
    map_script MAP_SCRIPT_ON_RESUME, IcePath_B1F_SetHoleWarp
    .byte 0

IcePath_B1F_InitCrackedIce:
    setvar VAR_ICE_STEP_COUNT, 1
    end

IcePath_B1F_SetHoleWarp:
    setstepcallback STEP_CB_CRACKED_FLOOR
    setholewarp MAP_ICE_PATH_B2F
    end
