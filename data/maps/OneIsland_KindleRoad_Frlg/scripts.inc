OneIsland_KindleRoad_Frlg_MapScripts::
        map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_KindleRoad_OnTransition
	.byte 0

OneIsland_KindleRoad_OnTransition::
        call OneIsland_KindleRoad_EventScript_UpdateTapuBulu
        end


OneIsland_KindleRoad_EventScript_UpdateTapuBulu::
        setflag FLAG_HIDE_KINDLE_ROAD_TAPU_BULU
        goto_if_unset FLAG_DEFEATED_RAINBOW_CAVE_DUO, OneIsland_KindleRoad_EventScript_UpdateTapuBuluReturn
        goto_if_set FLAG_DEFEATED_TAPU_BULU, OneIsland_KindleRoad_EventScript_UpdateTapuBuluReturn
        clearflag FLAG_HIDE_KINDLE_ROAD_TAPU_BULU

OneIsland_KindleRoad_EventScript_UpdateTapuBuluReturn::
        return

OneIsland_KindleRoad_EventScript_RouteSign::
	msgbox OneIsland_KindleRoad_Text_RouteSign, MSGBOX_SIGN
	end

OneIsland_KindleRoad_EventScript_EmberSpaSign::
	msgbox OneIsland_KindleRoad_Text_EmberSpaSign, MSGBOX_SIGN
	end

OneIsland_KindleRoad_Text_MariaIntro::
	.string "The weather's gorgeous!\n"
	.string "Perfect for a battle!$"

OneIsland_KindleRoad_Text_MariaDefeat::
	.string "Aiyeeeeh!$"

OneIsland_KindleRoad_Text_MariaPostBattle::
	.string "Please don't splash my face!\n"
	.string "You'll ruin the makeup.$"

OneIsland_KindleRoad_Text_AbigailIntro::
	.string "I'm beginning to get a sunburn…$"

OneIsland_KindleRoad_Text_AbigailDefeat::
	.string "Oh, you're so awful.$"

OneIsland_KindleRoad_Text_AbigailPostBattle::
	.string "I like that cap you have.\n"
	.string "Maybe I should wear one, too…$"

OneIsland_KindleRoad_Text_FinnIntro::
	.string "Seen from here, MT. EMBER towers\n"
	.string "into the sky.$"

OneIsland_KindleRoad_Text_FinnDefeat::
	.string "Well, aren't you tough?$"

OneIsland_KindleRoad_Text_FinnPostBattle::
	.string "The sky is immense around these\n"
	.string "parts.$"

OneIsland_KindleRoad_Text_GarrettIntro::
	.string "I took a break from swimming,\n"
	.string "only to have you challenge me?$"

OneIsland_KindleRoad_Text_GarrettDefeat::
	.string "Hey, what the…\n"
	.string "You're good, you!$"

OneIsland_KindleRoad_Text_GarrettPostBattle::
	.string "Instead of using SURF all the time,\n"
	.string "you should swim some.$"

OneIsland_KindleRoad_Text_TommyIntro::
	.string "Wait! Wait a second!\n"
	.string "I think I've hooked a big one!$"

OneIsland_KindleRoad_Text_TommyDefeat::
	.string "I've lost it all again…$"

OneIsland_KindleRoad_Text_TommyPostBattle::
	.string "Not only did I lose, the big one\n"
	.string "got away from me, too!$"

OneIsland_KindleRoad_Text_SharonIntro::
	.string "Could you help me out with my\n"
	.string "training?$"

OneIsland_KindleRoad_Text_SharonDefeat::
	.string "You were a cut above me.$"

OneIsland_KindleRoad_Text_SharonPostBattle::
	.string "It's clear that you're skilled.\n"
	.string "I like you!$"

OneIsland_KindleRoad_Text_TanyaIntro::
	.string "There isn't a day in which we don't\n"
	.string "train!$"

OneIsland_KindleRoad_Text_TanyaDefeat::
	.string "I'm such a fool!$"

OneIsland_KindleRoad_Text_TanyaPostBattle::
	.string "I'll train even harder from now on!$"

OneIsland_KindleRoad_Text_SheaIntro::
	.string "Every morning, before breakfast,\n"
	.string "I swim around this island.$"

OneIsland_KindleRoad_Text_SheaDefeat::
	.string "Gasp…\n"
	.string "Gasp…$"

OneIsland_KindleRoad_Text_SheaPostBattle::
	.string "I lost because I'm pooped from all\n"
	.string "the running I did…$"

OneIsland_KindleRoad_Text_HughIntro::
	.string "Dress appropriately for battle!\n"
	.string "Lose that frivolous outfit!$"

OneIsland_KindleRoad_Text_HughDefeat::
	.string "Why me?!$"

OneIsland_KindleRoad_Text_HughPostBattle::
	.string "Even martial artists are becoming\n"
	.string "fashion conscious these days…$"

OneIsland_KindleRoad_Text_BryceIntro::
	.string "You know, everything tastes great\n"
	.string "when you're out in the wild.$"

OneIsland_KindleRoad_Text_BryceDefeat::
	.string "Awww, blown!$"

OneIsland_KindleRoad_Text_BrycePostBattle::
	.string "The water in volcanic regions is\n"
	.string "delicious.$"

OneIsland_KindleRoad_Text_ClaireIntro::
	.string "My lunch filled us up, so will you\n"
	.string "battle us for some exercise?$"

OneIsland_KindleRoad_Text_ClaireDefeat::
	.string "That made me all sweaty.$"

OneIsland_KindleRoad_Text_ClairePostBattle::
	.string "What should I do?\n"
	.string "I feel famished again.$"

OneIsland_KindleRoad_Text_KiaIntro::
	.string "KIA: My big brother and I make\n"
	.string "an awesome combination!$"

OneIsland_KindleRoad_Text_KiaDefeat::
	.string "KIA: Huh?!\n"
	.string "I can't believe it!$"

OneIsland_KindleRoad_Text_KiaPostBattle::
	.string "KIA: How could there be anyone\n"
	.string "better than my big brother?$"

OneIsland_KindleRoad_Text_KiaNotEnoughMons::
	.string "KIA: If you want to battle with\n"
	.string "us, you have to bring at least two\l"
	.string "POKéMON with you.$"

OneIsland_KindleRoad_Text_MikIntro::
	.string "MIK: Together with KIA, I'm afraid\n"
	.string "of nothing!$"

OneIsland_KindleRoad_Text_MikDefeat::
	.string "MIK: Whoa!\n"
	.string "That's too much!$"

OneIsland_KindleRoad_Text_MikPostBattle::
	.string "MIK: How could my combination\n"
	.string "with KIA fail?$"

OneIsland_KindleRoad_Text_MikNotEnoughMons::
	.string "MIK: Hey, do you want to battle\n"
	.string "with us two?\p"
	.string "Bring two or more POKéMON with\n"
	.string "you, then.$"

OneIsland_KindleRoad_Text_RouteSign::
	.string "This is KINDLE ROAD.\p"
	.string "Go straight for MT. EMBER.$"

OneIsland_KindleRoad_Text_EmberSpaSign::
	.string "Light the Fire in Your Heart!\n"
	.string "EMBER SPA$"



OneIsland_KindleRoad_EventScript_TapuBulu::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_TAPU_BULU, CRY_MODE_ENCOUNTER
        message OneIsland_KindleRoad_Text_TapuBulu
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_TAPU_BULU, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, OneIsland_KindleRoad_EventScript_TapuBuluGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, OneIsland_KindleRoad_EventScript_TapuBuluGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, OneIsland_KindleRoad_EventScript_TapuBuluRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, OneIsland_KindleRoad_EventScript_TapuBuluRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, OneIsland_KindleRoad_EventScript_TapuBuluRan
        setflag FLAG_DEFEATED_TAPU_BULU
        setflag FLAG_HIDE_KINDLE_ROAD_TAPU_BULU
        release
        end

OneIsland_KindleRoad_EventScript_TapuBuluGone::
        setflag FLAG_DEFEATED_TAPU_BULU
        setflag FLAG_HIDE_KINDLE_ROAD_TAPU_BULU
        goto EventScript_RemoveStaticMon
        end

OneIsland_KindleRoad_EventScript_TapuBuluRan::
        setflag FLAG_DEFEATED_TAPU_BULU
        setflag FLAG_HIDE_KINDLE_ROAD_TAPU_BULU
        setvar VAR_0x8004, SPECIES_TAPU_BULU
        goto EventScript_MonFlewAway
        end

OneIsland_KindleRoad_Text_TapuBulu::
        .string "Tapu Bulu!$"
