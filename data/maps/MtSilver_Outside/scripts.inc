@ Johto V4: MtSilver_Outside, geografia; nessuna storia o NPC
MtSilver_Outside_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, MtSilver_Outside_UpdateDayNight
    .byte 0

MtSilver_Outside_UpdateDayNight:
    gettimeofday
    goto_if_eq VAR_0x8000, TIME_NIGHT, MtSilver_Outside_ShowNight
    clearflag FLAG_TEMP_1F
    setflag FLAG_TEMP_1E
    end

MtSilver_Outside_ShowNight:
    clearflag FLAG_TEMP_1E
    setflag FLAG_TEMP_1F
    end
