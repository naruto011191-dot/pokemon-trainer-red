MtSilver_1F_MoltresRoom_MapScripts::
    .byte 0

MtSilver_1F_MoltresRoom_EventScript_Volcarona::
    lock
    faceplayer
    playmoncry SPECIES_VOLCARONA, CRY_MODE_ENCOUNTER
    waitmoncry
    setwildbattle SPECIES_VOLCARONA, 70
    dowildbattle
    specialvar VAR_RESULT, GetBattleOutcome
    call_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MtSilver_1F_MoltresRoom_EventScript_VolcaronaCaught
    release
    end

MtSilver_1F_MoltresRoom_EventScript_VolcaronaCaught:
    setflag FLAG_MT_SILVER_VOLCARONA_CAUGHT
    removeobject VAR_LAST_TALKED
    return
