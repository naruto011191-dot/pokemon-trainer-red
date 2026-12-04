NavelRock_Fork_Frlg_MapScripts::
	.byte 0

NavelRock_Fork_EventScript_SignRestingPlace::
        msgbox NavelRock_Fork_Text_SignRestingPlace, MSGBOX_SIGN
        end

NavelRock_Fork_EventScript_SignLightning::
        msgbox NavelRock_Fork_Text_SignLightning, MSGBOX_SIGN
        end

NavelRock_Fork_EventScript_SignWaters::
        msgbox NavelRock_Fork_Text_SignWaters, MSGBOX_SIGN
        end

NavelRock_Fork_EventScript_SignVolcano::
        msgbox NavelRock_Fork_Text_SignVolcano, MSGBOX_SIGN
        end

NavelRock_Fork_EventScript_SignLegendOfTheSkies::
        msgbox NavelRock_Fork_Text_SignLegendOfTheSkies, MSGBOX_SIGN
        end

NavelRock_Fork_EventScript_SignLegendOfTheDepths::
        msgbox NavelRock_Fork_Text_SignLegendOfTheDepths, MSGBOX_SIGN
        end

NavelRock_Fork_Text_SignRestingPlace:
        .string "The resting place of\n"
        .string "Johto's legends.$"

NavelRock_Fork_Text_SignLightning:
        .string "The Lightning$"

NavelRock_Fork_Text_SignWaters:
        .string "The Waters$"

NavelRock_Fork_Text_SignVolcano:
        .string "The Volcano$"

NavelRock_Fork_Text_SignLegendOfTheSkies:
        .string "The Legend of the Skies$"

NavelRock_Fork_Text_SignLegendOfTheDepths:
        .string "The Legend of the Depths$"

NavelRock_Fork_EventScript_Entei::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_ENTEI, CRY_MODE_ENCOUNTER
        message NavelRock_Fork_Text_Entei
        waitmessage
        waitmoncry
        delay 20
        setwildbattle SPECIES_ENTEI, 50
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, NavelRock_Fork_EventScript_EnteiGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, NavelRock_Fork_EventScript_EnteiGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NavelRock_Fork_EventScript_EnteiRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NavelRock_Fork_EventScript_EnteiRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, NavelRock_Fork_EventScript_EnteiRan
        setflag FLAG_FOUGHT_NAVEL_ROCK_ENTEI
        release
        end

NavelRock_Fork_EventScript_EnteiGone::
        setflag FLAG_FOUGHT_NAVEL_ROCK_ENTEI
        goto EventScript_RemoveStaticMon
        end

NavelRock_Fork_EventScript_EnteiRan::
        setflag FLAG_FOUGHT_NAVEL_ROCK_ENTEI
        setvar VAR_0x8004, SPECIES_ENTEI
        goto EventScript_MonFlewAway
        end


NavelRock_Fork_EventScript_Raikou::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_RAIKOU, CRY_MODE_ENCOUNTER
        message NavelRock_Fork_Text_Raikou
        waitmessage
        waitmoncry
        delay 20
        setwildbattle SPECIES_RAIKOU, 50
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, NavelRock_Fork_EventScript_RaikouGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, NavelRock_Fork_EventScript_RaikouGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NavelRock_Fork_EventScript_RaikouRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NavelRock_Fork_EventScript_RaikouRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, NavelRock_Fork_EventScript_RaikouRan
        setflag FLAG_FOUGHT_NAVEL_ROCK_RAIKOU
        release
        end

NavelRock_Fork_EventScript_RaikouGone::
        setflag FLAG_FOUGHT_NAVEL_ROCK_RAIKOU
        goto EventScript_RemoveStaticMon
        end

NavelRock_Fork_EventScript_RaikouRan::
        setflag FLAG_FOUGHT_NAVEL_ROCK_RAIKOU
        setvar VAR_0x8004, SPECIES_RAIKOU
        goto EventScript_MonFlewAway
        end


NavelRock_Fork_EventScript_Suicune::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_SUICUNE, CRY_MODE_ENCOUNTER
        message NavelRock_Fork_Text_Suicune
        waitmessage
        waitmoncry
        delay 20
        setwildbattle SPECIES_SUICUNE, 50
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, NavelRock_Fork_EventScript_SuicuneGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, NavelRock_Fork_EventScript_SuicuneGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, NavelRock_Fork_EventScript_SuicuneRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, NavelRock_Fork_EventScript_SuicuneRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, NavelRock_Fork_EventScript_SuicuneRan
        setflag FLAG_FOUGHT_NAVEL_ROCK_SUICUNE
        release
        end

NavelRock_Fork_EventScript_SuicuneGone::
        setflag FLAG_FOUGHT_NAVEL_ROCK_SUICUNE
        goto EventScript_RemoveStaticMon
        end

NavelRock_Fork_EventScript_SuicuneRan::
        setflag FLAG_FOUGHT_NAVEL_ROCK_SUICUNE
        setvar VAR_0x8004, SPECIES_SUICUNE
        goto EventScript_MonFlewAway
        end


NavelRock_Fork_Text_Entei::
        .string "Entei!$"

NavelRock_Fork_Text_Raikou::
        .string "Raikou!$"

NavelRock_Fork_Text_Suicune::
        .string "Suicune!$"
