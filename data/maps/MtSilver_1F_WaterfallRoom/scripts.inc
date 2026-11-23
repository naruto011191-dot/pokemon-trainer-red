@ Johto V4: MtSilver_1F_WaterfallRoom, geografia; nessuna storia o NPC
MtSilver_1F_WaterfallRoom_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, MtSilver_1F_WaterfallRoom_UpdateDayNight
    .byte 0

MtSilver_1F_WaterfallRoom_UpdateDayNight:
    gettimeofday
    goto_if_eq VAR_0x8000, TIME_NIGHT, MtSilver_1F_WaterfallRoom_ShowNight
    clearflag FLAG_TEMP_1F
    setflag FLAG_TEMP_1E
    end

MtSilver_1F_WaterfallRoom_ShowNight:
    clearflag FLAG_TEMP_1E
    setflag FLAG_TEMP_1F
    end

MtSilver_1F_WaterfallRoom_EventScript_FullRestore::
    finditem ITEM_FULL_RESTORE
    end

MtSilver_1F_WaterfallRoom_EventScript_MaxPotion::
    finditem ITEM_MAX_POTION
    end

MtSilver_1F_WaterfallRoom_EventScript_DireHit::
    finditem ITEM_DIRE_HIT
    end

MtSilver_1F_WaterfallRoom_EventScript_UltraBall::
    finditem ITEM_ULTRA_BALL
    end
