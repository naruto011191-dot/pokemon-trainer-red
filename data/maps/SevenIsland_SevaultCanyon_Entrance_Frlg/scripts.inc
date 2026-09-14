SevenIsland_SevaultCanyon_Entrance_Frlg_MapScripts::
        map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_SevaultCanyon_Entrance_OnTransition
	.byte 0

SevenIsland_SevaultCanyon_Entrance_OnTransition::
        call SevenIsland_SevaultCanyon_Entrance_EventScript_UpdateTapuLele
        end


SevenIsland_SevaultCanyon_Entrance_EventScript_UpdateTapuLele::
        setflag FLAG_HIDE_SEVAULT_ENTRANCE_TAPU_LELE
        goto_if_unset FLAG_DEFEATED_RAINBOW_CAVE_DUO, SevenIsland_SevaultCanyon_Entrance_EventScript_UpdateTapuLeleReturn
        goto_if_set FLAG_DEFEATED_TAPU_LELE, SevenIsland_SevaultCanyon_Entrance_EventScript_UpdateTapuLeleReturn
        clearflag FLAG_HIDE_SEVAULT_ENTRANCE_TAPU_LELE

SevenIsland_SevaultCanyon_Entrance_EventScript_UpdateTapuLeleReturn::
        return

SevenIsland_SevaultCanyon_Entrance_EventScript_RouteSign::
	msgbox SevenIsland_SevaultCanyon_Entrance_Text_RouteSign, MSGBOX_SIGN
	end

SevenIsland_SevaultCanyon_Entrance_Text_MiahIntro::
	.string "Kyahaha!\n"
	.string "I'll flick you away effortlessly!$"

SevenIsland_SevaultCanyon_Entrance_Text_MiahDefeat::
	.string "Tch!\n"
	.string "Too strong for me!$"

SevenIsland_SevaultCanyon_Entrance_Text_MiahPostBattle::
	.string "What's that?\n"
	.string "I don't act the way I look?\p"
	.string "Heh, that's a part of my strategy!$"

SevenIsland_SevaultCanyon_Entrance_Text_MasonIntro::
	.string "Howdy!\n"
	.string "Are you a member of my fan club?$"

SevenIsland_SevaultCanyon_Entrance_Text_MasonDefeat::
	.string "Oh, so you're not a fan…\p"
	.string "Well, I can change that.\n"
	.string "Let me sing for you!$"

SevenIsland_SevaultCanyon_Entrance_Text_MasonPostBattle::
	.string "Lalalah…\n"
	.string "My POKéMON, I send them out,\l"
	.string "all the girls scream and shout!$"

SevenIsland_SevaultCanyon_Entrance_Text_NicolasIntro::
	.string "This island is too spread out…\n"
	.string "It's not easy patrolling the place.$"

SevenIsland_SevaultCanyon_Entrance_Text_NicolasDefeat::
	.string "Uh-huh…$"

SevenIsland_SevaultCanyon_Entrance_Text_NicolasPostBattle::
	.string "TRAINERS like you from cities,\n"
	.string "they sure are tough.\p"
	.string "You'll be headed for the TOWER,\n"
	.string "won't you?$"

SevenIsland_SevaultCanyon_Entrance_Text_MadelineIntro::
	.string "I punish people who abuse\n"
	.string "POKéMON!$"

SevenIsland_SevaultCanyon_Entrance_Text_MadelineDefeat::
	.string "You don't seem to be a problem\n"
	.string "TRAINER.$"

SevenIsland_SevaultCanyon_Entrance_Text_MadelinePostBattle::
	.string "If you treat your POKéMON with\n"
	.string "kindness, they'll understand.$"

SevenIsland_SevaultCanyon_Entrance_Text_EveIntro::
	.string "EVE: I'll team up with JON and\n"
	.string "battle together.$"

SevenIsland_SevaultCanyon_Entrance_Text_EveDefeat::
	.string "EVE: Me and JON, we lost.\n"
	.string "Ehehe.$"

SevenIsland_SevaultCanyon_Entrance_Text_EvePostBattle::
	.string "EVE: I'm going to work harder with\n"
	.string "JON.$"

SevenIsland_SevaultCanyon_Entrance_Text_EveNotEnoughMons::
	.string "EVE: I want to team up with JON\n"
	.string "when I battle you.\p"
	.string "Come back with two POKéMON, okay?$"

SevenIsland_SevaultCanyon_Entrance_Text_JonIntro::
	.string "JON: When I'm with EVE, it feels\n"
	.string "like we could never lose.$"

SevenIsland_SevaultCanyon_Entrance_Text_JonDefeat::
	.string "JON: When I'm with EVE,\n"
	.string "it doesn't feel like I've lost!$"

SevenIsland_SevaultCanyon_Entrance_Text_JonPostBattle::
	.string "JON: When I'm with EVE, I feel\n"
	.string "giddy whether I win or lose.\p"
	.string "It's magical!$"

SevenIsland_SevaultCanyon_Entrance_Text_JonNotEnoughMons::
	.string "JON: If it's with EVE, I'll be\n"
	.string "happy to battle with you.\p"
	.string "So, I'd like to make it a\n"
	.string "two-on-two battle, if I may.$"

SevenIsland_SevaultCanyon_Entrance_Text_RouteSign::
	.string "SEVAULT CANYON ENTRANCE\p"
	.string "TRAINERS are asked to refrain from\n"
	.string "damaging plants in the CANYON.$"



SevenIsland_SevaultCanyon_Entrance_EventScript_TapuLele::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_TAPU_LELE, CRY_MODE_ENCOUNTER
        message SevenIsland_SevaultCanyon_Entrance_Text_TapuLele
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_TAPU_LELE, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, SevenIsland_SevaultCanyon_Entrance_EventScript_TapuLeleGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SevenIsland_SevaultCanyon_Entrance_EventScript_TapuLeleGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SevenIsland_SevaultCanyon_Entrance_EventScript_TapuLeleRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SevenIsland_SevaultCanyon_Entrance_EventScript_TapuLeleRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, SevenIsland_SevaultCanyon_Entrance_EventScript_TapuLeleRan
        setflag FLAG_DEFEATED_TAPU_LELE
        setflag FLAG_HIDE_SEVAULT_ENTRANCE_TAPU_LELE
        release
        end

SevenIsland_SevaultCanyon_Entrance_EventScript_TapuLeleGone::
        setflag FLAG_DEFEATED_TAPU_LELE
        setflag FLAG_HIDE_SEVAULT_ENTRANCE_TAPU_LELE
        goto EventScript_RemoveStaticMon
        end

SevenIsland_SevaultCanyon_Entrance_EventScript_TapuLeleRan::
        setflag FLAG_DEFEATED_TAPU_LELE
        setflag FLAG_HIDE_SEVAULT_ENTRANCE_TAPU_LELE
        setvar VAR_0x8004, SPECIES_TAPU_LELE
        goto EventScript_MonFlewAway
        end

SevenIsland_SevaultCanyon_Entrance_Text_TapuLele::
        .string "Tapu Lele!$"
