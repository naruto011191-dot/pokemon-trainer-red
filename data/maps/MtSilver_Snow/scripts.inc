@ Johto V4: MtSilver_Snow, geografia; nessuna storia o NPC
MtSilver_Snow_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, MtSilver_Snow_UpdateDayNight
    .byte 0

MtSilver_Snow_UpdateDayNight:
    gettimeofday
    goto_if_eq VAR_0x8000, TIME_NIGHT, MtSilver_Snow_ShowNight
    clearflag FLAG_TEMP_1F
    setflag FLAG_TEMP_1E
    end

MtSilver_Snow_ShowNight:
    clearflag FLAG_TEMP_1E
    setflag FLAG_TEMP_1F
    end

MtSilver_Snow_EventScript_RareCandy::
    finditem ITEM_RARE_CANDY
    end

MtSilver_Snow_EventScript_NevermeltIce::
    finditem ITEM_NEVER_MELT_ICE
    end
