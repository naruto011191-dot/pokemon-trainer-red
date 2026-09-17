SixIsland_GreenPath_Frlg_MapScripts::
        map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_GreenPath_OnTransition
        .byte 0

SixIsland_GreenPath_OnTransition::
        clearflag FLAG_HYBRID_FOSSILS_WAITING
        setflag FLAG_HIDE_OAK_COSMOG_GREEN_PATH
        goto_if_unset FLAG_SENT_TO_ALTERING_CAVE_BY_CELIO, SixIsland_GreenPath_OnTransitionReturn
        goto_if_set FLAG_GOT_COSMOG_FROM_OAK_GREEN_PATH, SixIsland_GreenPath_OnTransitionReturn
        clearflag FLAG_HIDE_OAK_COSMOG_GREEN_PATH

SixIsland_GreenPath_OnTransitionReturn::
        end

SixIsland_GreenPath_EventScript_RightRouteSign::
	msgbox SixIsland_GreenPath_Text_LeftRouteSign, MSGBOX_SIGN
	end

SixIsland_GreenPath_EventScript_LeftRouteSign::
	msgbox SixIsland_GreenPath_Text_RightRouteSign, MSGBOX_SIGN
	end

SixIsland_GreenPath_Text_JaclynIntro::
	.string "…Huh?\p"
	.string "I was envisioning my house, but\n"
	.string "this is where I TELEPORT?$"

SixIsland_GreenPath_Text_JaclynDefeat::
	.string "Big boo-boo!$"

SixIsland_GreenPath_Text_JaclynPostBattle::
	.string "I am so scatterbrained!\p"
	.string "I need to focus so I can TELEPORT\n"
	.string "properly to my house!$"

SixIsland_GreenPath_Text_LeftRouteSign::
	.string "GREEN PATH\n"
	.string "PATTERN BUSH AHEAD$"

SixIsland_GreenPath_Text_RightRouteSign::
	.string "GREEN PATH\n"
	.string "Think Green, Keep Nature Clean!$"


SixIsland_GreenPath_EventScript_OakCosmogTrigger::
    goto_if_unset FLAG_SENT_TO_ALTERING_CAVE_BY_CELIO, SixIsland_GreenPath_EventScript_OakCosmogTriggerEnd
    goto_if_set FLAG_GOT_COSMOG_FROM_OAK_GREEN_PATH, SixIsland_GreenPath_EventScript_OakCosmogTriggerEnd
    lockall
    applymovement LOCALID_OAK_COSMOG, Common_Movement_FacePlayer
    waitmovement 0
    msgbox SixIsland_GreenPath_Text_OakCosmogIntro
    checkitemspace ITEM_N_LUNARIZER, 1
    goto_if_eq VAR_RESULT, FALSE, SixIsland_GreenPath_EventScript_OakCosmogNoBagSpace
    givemon SPECIES_COSMOG, 5
    giveitem ITEM_N_LUNARIZER, 1
    setflag FLAG_GOT_COSMOG_FROM_OAK_GREEN_PATH
    msgbox SixIsland_GreenPath_Text_OakCosmogAfter
    removeobject LOCALID_OAK_COSMOG
    releaseall
    end

SixIsland_GreenPath_EventScript_OakCosmogNoBagSpace::
    msgbox SixIsland_GreenPath_Text_OakCosmogNoBagSpace
    releaseall
    end

SixIsland_GreenPath_EventScript_OakCosmogTriggerEnd::
    end

SixIsland_GreenPath_EventScript_OakCosmog::
    lock
    faceplayer
    goto_if_unset FLAG_SENT_TO_ALTERING_CAVE_BY_CELIO, SixIsland_GreenPath_EventScript_OakCosmogSilent
    goto_if_set FLAG_GOT_COSMOG_FROM_OAK_GREEN_PATH, SixIsland_GreenPath_EventScript_OakCosmogSilent
    msgbox SixIsland_GreenPath_Text_OakCosmogIntro
    checkitemspace ITEM_N_LUNARIZER, 1
    goto_if_eq VAR_RESULT, FALSE, SixIsland_GreenPath_EventScript_OakCosmogNoBagSpaceObject
    givemon SPECIES_COSMOG, 5
    giveitem ITEM_N_LUNARIZER, 1
    setflag FLAG_GOT_COSMOG_FROM_OAK_GREEN_PATH
    msgbox SixIsland_GreenPath_Text_OakCosmogAfter
    removeobject LOCALID_OAK_COSMOG
    release
    end

SixIsland_GreenPath_EventScript_OakCosmogNoBagSpaceObject::
    msgbox SixIsland_GreenPath_Text_OakCosmogNoBagSpace
    release
    end

SixIsland_GreenPath_EventScript_OakCosmogSilent::
    release
    end

SixIsland_GreenPath_Text_OakCosmogIntro::
    .string "OAK: There you are!\n"
    .string "I've been waiting for you!\p"
    .string "Quick, take this before\n"
    .string "TEAM RAINBOW finds me!$"

SixIsland_GreenPath_Text_OakCosmogAfter::
    .string "OAK: Take the N-LUNARIZER too.\p"
    .string "You'll need both.\p"
    .string "Now go!$"

SixIsland_GreenPath_Text_OakCosmogNoBagSpace::
    .string "OAK: Your BAG is full!\p"
    .string "Make room and come back.\n"
    .string "Hurry!$"

