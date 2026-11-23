@ Johto V4: MtSilver_MountainSide, geografia; nessuna storia o NPC
MtSilver_MountainSide_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, MtSilver_MountainSide_UpdateDayNight
    .byte 0

MtSilver_MountainSide_UpdateDayNight:
    gettimeofday
    goto_if_eq VAR_0x8000, TIME_NIGHT, MtSilver_MountainSide_ShowNight
    clearflag FLAG_TEMP_1F
    setflag FLAG_TEMP_1E
    end

MtSilver_MountainSide_ShowNight:
    clearflag FLAG_TEMP_1E
    setflag FLAG_TEMP_1F
    end
