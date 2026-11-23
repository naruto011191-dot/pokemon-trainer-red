MtSilver_1F_MoltresRoom_MapScripts::
    .byte 0

MtSilver_1F_MoltresRoom_EventScript_Duraludon::
    lock
    faceplayer
    playmoncry SPECIES_DURALUDON, CRY_MODE_ENCOUNTER
    waitmoncry
    setwildbattle SPECIES_DURALUDON, 70
    special SetScriptedWildMonShiny
    dowildbattle
    specialvar VAR_RESULT, GetBattleOutcome
    call_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MtSilver_1F_MoltresRoom_EventScript_DuraludonCaught
    release
    end

MtSilver_1F_MoltresRoom_EventScript_DuraludonCaught:
    setflag FLAG_MT_SILVER_DURALUDON_CAUGHT
    removeobject VAR_LAST_TALKED
    return
