SixIsland_AlteringCave_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_AlteringCave_OnTransition
	.byte 0

SixIsland_AlteringCave_OnTransition::
        clearflag FLAG_HYBRID_FOSSILS_WAITING
        setworldmapflag FLAG_WORLD_MAP_SIX_ISLAND_ALTERING_CAVE

        call SixIsland_AlteringCave_EventScript_UpdateGiovanni
        call SixIsland_AlteringCave_EventScript_UpdateRainbowScene

        goto_if_unset FLAG_SYS_GAME_CLEAR, SixIsland_AlteringCave_EventScript_HideRegis
        goto_if_unset FLAG_RECOVERED_SAPPHIRE, SixIsland_AlteringCave_EventScript_HideRegis

        call SixIsland_AlteringCave_EventScript_UpdateRegirock
        call SixIsland_AlteringCave_EventScript_UpdateRegice
        call SixIsland_AlteringCave_EventScript_UpdateRegisteel
        end

SixIsland_AlteringCave_EventScript_HideRegis::
        setflag FLAG_HIDE_ALTERING_CAVE_REGIROCK
        setflag FLAG_HIDE_ALTERING_CAVE_REGICE
        setflag FLAG_HIDE_ALTERING_CAVE_REGISTEEL
        end

SixIsland_AlteringCave_EventScript_UpdateRainbowScene::
        setflag FLAG_HIDE_RAINBOW_CAVE_SCENE
        goto_if_unset FLAG_GOT_COSMOG_FROM_OAK_GREEN_PATH, SixIsland_AlteringCave_EventScript_UpdateRainbowSceneReturn
        goto_if_set FLAG_DEFEATED_RAINBOW_CAVE_DUO, SixIsland_AlteringCave_EventScript_UpdateRainbowSceneReturn
        clearflag FLAG_HIDE_RAINBOW_CAVE_SCENE

SixIsland_AlteringCave_EventScript_UpdateRainbowSceneReturn::
        return

SixIsland_AlteringCave_EventScript_UpdateGiovanni::
        setflag FLAG_HIDE_ALTERING_CAVE_GIOVANNI
        goto_if_unset FLAG_SYS_GAME_CLEAR, SixIsland_AlteringCave_EventScript_UpdateGiovanniReturn
        goto_if_unset FLAG_RECOVERED_SAPPHIRE, SixIsland_AlteringCave_EventScript_UpdateGiovanniReturn
        goto_if_set FLAG_DEFEATED_GIOVANNI_ISLE_CLEAR, SixIsland_AlteringCave_EventScript_UpdateGiovanniReturn
        clearflag FLAG_HIDE_ALTERING_CAVE_GIOVANNI

SixIsland_AlteringCave_EventScript_UpdateGiovanniReturn::
        return

SixIsland_AlteringCave_EventScript_UpdateRegirock::
        goto_if_set FLAG_DEFEATED_REGIROCK, SixIsland_AlteringCave_EventScript_HideRegirock
        clearflag FLAG_HIDE_ALTERING_CAVE_REGIROCK
        return

SixIsland_AlteringCave_EventScript_HideRegirock::
        setflag FLAG_HIDE_ALTERING_CAVE_REGIROCK
        return

SixIsland_AlteringCave_EventScript_UpdateRegice::
        goto_if_set FLAG_DEFEATED_REGICE, SixIsland_AlteringCave_EventScript_HideRegice
        clearflag FLAG_HIDE_ALTERING_CAVE_REGICE
        return

SixIsland_AlteringCave_EventScript_HideRegice::
        setflag FLAG_HIDE_ALTERING_CAVE_REGICE
        return

SixIsland_AlteringCave_EventScript_UpdateRegisteel::
        goto_if_set FLAG_DEFEATED_REGISTEEL, SixIsland_AlteringCave_EventScript_HideRegisteel
        clearflag FLAG_HIDE_ALTERING_CAVE_REGISTEEL
        return

SixIsland_AlteringCave_EventScript_HideRegisteel::
        setflag FLAG_HIDE_ALTERING_CAVE_REGISTEEL
        return

SixIsland_AlteringCave_EventScript_Regirock::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_REGIROCK, CRY_MODE_ENCOUNTER
        message SixIsland_AlteringCave_Text_Regirock
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_REGIROCK, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, SixIsland_AlteringCave_EventScript_RegirockGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SixIsland_AlteringCave_EventScript_RegirockGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SixIsland_AlteringCave_EventScript_RegirockRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SixIsland_AlteringCave_EventScript_RegirockRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, SixIsland_AlteringCave_EventScript_RegirockRan
        setflag FLAG_DEFEATED_REGIROCK
        setflag FLAG_HIDE_ALTERING_CAVE_REGIROCK
        release
        end

SixIsland_AlteringCave_EventScript_RegirockGone::
        setflag FLAG_DEFEATED_REGIROCK
        setflag FLAG_HIDE_ALTERING_CAVE_REGIROCK
        goto EventScript_RemoveStaticMon
        end

SixIsland_AlteringCave_EventScript_RegirockRan::
        setflag FLAG_DEFEATED_REGIROCK
        setflag FLAG_HIDE_ALTERING_CAVE_REGIROCK
        setvar VAR_0x8004, SPECIES_REGIROCK
        goto EventScript_MonFlewAway
        end

SixIsland_AlteringCave_Text_Regirock::
        .string "Regirock!$"


SixIsland_AlteringCave_EventScript_Regice::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_REGICE, CRY_MODE_ENCOUNTER
        message SixIsland_AlteringCave_Text_Regice
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_REGICE, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, SixIsland_AlteringCave_EventScript_RegiceGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SixIsland_AlteringCave_EventScript_RegiceGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SixIsland_AlteringCave_EventScript_RegiceRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SixIsland_AlteringCave_EventScript_RegiceRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, SixIsland_AlteringCave_EventScript_RegiceRan
        setflag FLAG_DEFEATED_REGICE
        setflag FLAG_HIDE_ALTERING_CAVE_REGICE
        release
        end

SixIsland_AlteringCave_EventScript_RegiceGone::
        setflag FLAG_DEFEATED_REGICE
        setflag FLAG_HIDE_ALTERING_CAVE_REGICE
        goto EventScript_RemoveStaticMon
        end

SixIsland_AlteringCave_EventScript_RegiceRan::
        setflag FLAG_DEFEATED_REGICE
        setflag FLAG_HIDE_ALTERING_CAVE_REGICE
        setvar VAR_0x8004, SPECIES_REGICE
        goto EventScript_MonFlewAway
        end

SixIsland_AlteringCave_Text_Regice::
        .string "Regice!$"


SixIsland_AlteringCave_EventScript_Registeel::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_REGISTEEL, CRY_MODE_ENCOUNTER
        message SixIsland_AlteringCave_Text_Registeel
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_REGISTEEL, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, SixIsland_AlteringCave_EventScript_RegisteelGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SixIsland_AlteringCave_EventScript_RegisteelGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SixIsland_AlteringCave_EventScript_RegisteelRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SixIsland_AlteringCave_EventScript_RegisteelRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, SixIsland_AlteringCave_EventScript_RegisteelRan
        setflag FLAG_DEFEATED_REGISTEEL
        setflag FLAG_HIDE_ALTERING_CAVE_REGISTEEL
        release
        end

SixIsland_AlteringCave_EventScript_RegisteelGone::
        setflag FLAG_DEFEATED_REGISTEEL
        setflag FLAG_HIDE_ALTERING_CAVE_REGISTEEL
        goto EventScript_RemoveStaticMon
        end

SixIsland_AlteringCave_EventScript_RegisteelRan::
        setflag FLAG_DEFEATED_REGISTEEL
        setflag FLAG_HIDE_ALTERING_CAVE_REGISTEEL
        setvar VAR_0x8004, SPECIES_REGISTEEL
        goto EventScript_MonFlewAway
        end

SixIsland_AlteringCave_Text_Registeel::
        .string "Registeel!$"



SixIsland_AlteringCave_EventScript_Giovanni::
        lock
        faceplayer
        trainerbattle_single TRAINER_GIOVANNI_ISLE_CLEAR, SixIsland_AlteringCave_Text_GiovanniIntro, SixIsland_AlteringCave_Text_GiovanniDefeat, SixIsland_AlteringCave_EventScript_DefeatedGiovanni, NO_MUSIC
        release
        end

SixIsland_AlteringCave_EventScript_DefeatedGiovanni::
        setflag FLAG_DEFEATED_GIOVANNI_ISLE_CLEAR
        setflag FLAG_HIDE_ALTERING_CAVE_GIOVANNI
        msgbox SixIsland_AlteringCave_Text_GiovanniAfterBattle, MSGBOX_DEFAULT
        removeobject LOCALID_GIOVANNI_ISLE_CLEAR
        release
        end

SixIsland_AlteringCave_Text_GiovanniIntro::
        .string "So, you've come this far...\p"
        .string "Very well.\n"
        .string "Show me your true strength!$"

SixIsland_AlteringCave_Text_GiovanniDefeat::
        .string "So this is the strength\n"
        .string "that conquered the LEAGUE...$"

SixIsland_AlteringCave_Text_GiovanniAfterBattle::
        .string "TEAM ROCKET is finished.\p"
        .string "This time, I leave KANTO\n"
        .string "in your hands.$"


@ ============================================================
@ TEAM RAINBOW - AQUA + MAGMA
@ ============================================================

SixIsland_AlteringCave_EventScript_RainbowDuo::
        goto_if_unset FLAG_GOT_COSMOG_FROM_OAK_GREEN_PATH, SixIsland_AlteringCave_EventScript_RainbowDuoEnd
        goto_if_set FLAG_DEFEATED_RAINBOW_CAVE_DUO, SixIsland_AlteringCave_EventScript_RainbowDuoEnd
        lockall
        msgbox SixIsland_AlteringCave_Text_RainbowDuoIntro, MSGBOX_DEFAULT
        trainerbattle_two_trainers TRAINER_RAINBOW_MAGMA, SixIsland_AlteringCave_Text_RainbowMagmaDefeat, TRAINER_RAINBOW_AQUA, SixIsland_AlteringCave_Text_RainbowAquaDefeat
        setflag FLAG_DEFEATED_RAINBOW_CAVE_DUO
        msgbox SixIsland_AlteringCave_Text_RainbowAfterBattle, MSGBOX_DEFAULT
        removeobject LOCALID_RAINBOW_MAGMA
        removeobject LOCALID_RAINBOW_AQUA
        msgbox SixIsland_AlteringCave_Text_BirchFreed, MSGBOX_DEFAULT
        setflag FLAG_HIDE_RAINBOW_CAVE_SCENE
        removeobject LOCALID_SAVE_BIRCH
        releaseall
        end

SixIsland_AlteringCave_EventScript_RainbowDuoEnd::
        end

SixIsland_AlteringCave_EventScript_BirchCaptured::
        lock
        faceplayer
        msgbox SixIsland_AlteringCave_Text_BirchCaptured
        release
        end

SixIsland_AlteringCave_Text_RainbowDuoIntro::
        .string "Hey! What are you doing here?\p"
        .string "Aren't you supposed to be\n"
        .string "in KANTO?$"

SixIsland_AlteringCave_Text_RainbowMagmaDefeat::
        .string "No way...$"

SixIsland_AlteringCave_Text_RainbowAquaDefeat::
        .string "How did we lose?!$"

SixIsland_AlteringCave_Text_RainbowDuoDefeat::
        .string "This wasn't part of the plan!$"

SixIsland_AlteringCave_Text_RainbowNeedTwoMons::
        .string "Come back when you have two\n"
        .string "POKéMON able to battle!$"

SixIsland_AlteringCave_Text_BirchCaptured::
        .string "BIRCH: Mmph! Mmph!$"

SixIsland_AlteringCave_Text_BirchFreed::
        .string "BIRCH: Thank you!\p"
        .string "You must be RED.\p"
        .string "Those people appeared out of\n"
        .string "nowhere.\p"
        .string "They were talking about some kind\n"
        .string "of plan...\p"
        .string "About you, OAK...\n"
        .string "and someone named COLRESS.$"



SixIsland_AlteringCave_EventScript_RainbowTriggerSafe::
        end


SixIsland_AlteringCave_Text_RainbowAfterBattle::
        .string "Damn it...\p"
        .string "If you're here, that means\n"
        .string "OAK is alone!$"
