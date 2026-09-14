MtEmber_RubyPath_1F_Frlg_MapScripts::
	.byte 0

MtEmber_RubyPath_1F_EventScript_heatran::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_HEATRAN, CRY_MODE_ENCOUNTER
        message MtEmber_RubyPath_1F_Text_Heatran
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_HEATRAN, 70, ITEM_NONE
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, MtEmber_RubyPath_1F_EventScript_HeatranGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, MtEmber_RubyPath_1F_EventScript_HeatranGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MtEmber_RubyPath_1F_EventScript_HeatranRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MtEmber_RubyPath_1F_EventScript_HeatranRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, MtEmber_RubyPath_1F_EventScript_HeatranRan
        setflag FLAG_FOUGHT_MT_EMBER_HEATRAN
        release
        end

MtEmber_RubyPath_1F_EventScript_HeatranGone::
        setflag FLAG_FOUGHT_MT_EMBER_HEATRAN
        goto EventScript_RemoveStaticMon
        end

MtEmber_RubyPath_1F_EventScript_HeatranRan::
        setflag FLAG_FOUGHT_MT_EMBER_HEATRAN
        setvar VAR_0x8004, SPECIES_HEATRAN
        goto EventScript_MonFlewAway
        end

MtEmber_RubyPath_1F_Text_Heatran::
        .string "HEATRAN roared from deep within\n"
        .string "the mountain!$"
