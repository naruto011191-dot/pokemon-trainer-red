.set LOCALID_ILEX_SHINY_CELEBI, 1

IlexForest_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, IlexForest_OnTransition
    .byte 0

IlexForest_OnTransition:
    setflag FLAG_TEMP_1
    end

IlexForest_EventScript_Shrine::
    lock
    goto_if_set FLAG_ILEX_SHINY_CELEBI_CAUGHT, IlexForest_EventScript_QuietShrine
    checkitem ITEM_GS_BALL, 1
    goto_if_eq VAR_RESULT, FALSE, IlexForest_EventScript_QuietShrine
    msgbox IlexForest_Text_OfferGSBall, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, IlexForest_EventScript_ReleaseShrine
    clearflag FLAG_TEMP_1
    addobject LOCALID_ILEX_SHINY_CELEBI
    playse SE_M_PETAL_DANCE
    playmoncry SPECIES_CELEBI, CRY_MODE_ENCOUNTER
    waitmoncry
    setwildbattle SPECIES_CELEBI, 70
    special SetScriptedWildMonShiny
    special SetIlexCelebiTimeRift
    special SetScriptedWildMonHiddenAbility
    special BattleSetup_StartLegendaryBattle
    specialvar VAR_RESULT, GetBattleOutcome
    call_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, IlexForest_EventScript_CelebiCaught
    setflag FLAG_TEMP_1
    removeobject LOCALID_ILEX_SHINY_CELEBI
    release
    end

IlexForest_EventScript_CelebiCaught:
    setflag FLAG_ILEX_SHINY_CELEBI_CAUGHT
    removeitem ITEM_GS_BALL, 1
    return

IlexForest_EventScript_QuietShrine:
    msgbox IlexForest_Text_QuietShrine, MSGBOX_DEFAULT
IlexForest_EventScript_ReleaseShrine:
    release
    end

IlexForest_Text_OfferGSBall:
    .string "The GS BALL is shaking.\p"
    .string "Place it in the shrine?$"

IlexForest_Text_QuietShrine:
    .string "A shrine to the forest's guardian.$"
