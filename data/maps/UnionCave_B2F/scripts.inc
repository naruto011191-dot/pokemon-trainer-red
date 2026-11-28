UnionCave_B2F_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, UnionCave_B2F_OnTransition
    .byte 0

UnionCave_B2F_OnTransition:
    setflag FLAG_TEMP_1
    goto_if_set FLAG_CAUGHT_UNION_CAVE_JELLICENT, UnionCave_B2F_HideJellicent
    specialvar VAR_RESULT, ScriptGetDayOfWeek
    goto_if_ne VAR_RESULT, WEEKDAY_FRI, UnionCave_B2F_HideJellicent
    clearflag FLAG_TEMP_1

UnionCave_B2F_HideJellicent:
    end

UnionCave_B2F_EventScript_Jellicent::
    lock
    faceplayer
    playmoncry SPECIES_JELLICENT, CRY_MODE_ENCOUNTER
    waitmoncry
    setwildbattle SPECIES_JELLICENT, 20
    special SetScriptedWildMonHiddenAbility
    dowildbattle
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, UnionCave_B2F_JellicentCaught
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, UnionCave_B2F_RemoveJellicent
    release
    end

UnionCave_B2F_JellicentCaught:
    setflag FLAG_CAUGHT_UNION_CAVE_JELLICENT
    @ fallthrough
UnionCave_B2F_RemoveJellicent:
    setflag FLAG_TEMP_1
    removeobject VAR_LAST_TALKED
    release
    end
