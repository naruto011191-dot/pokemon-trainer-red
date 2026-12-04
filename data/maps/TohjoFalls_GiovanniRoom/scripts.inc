.set LOCALID_TOHJO_OAK, 1
.set LOCALID_TOHJO_POLICEMAN, 2
.set LOCALID_TOHJO_GIOVANNI, 3

TohjoFalls_GiovanniRoom_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, TohjoFalls_GiovanniRoom_OnTransition
    .byte 0

TohjoFalls_GiovanniRoom_OnTransition:
    setflag FLAG_TEMP_3
    end

TohjoFalls_GiovanniRoom_EventScript_Oak::
    lock
    faceplayer
    goto_if_set FLAG_TOHJO_GIOVANNI_DEFEATED, TohjoFalls_GiovanniRoom_EventScript_OakAfterScene
    goto_if_set FLAG_ILEX_SHINY_CELEBI_CAUGHT, TohjoFalls_GiovanniRoom_EventScript_Scene
    goto_if_set FLAG_GIOVANNI_GS_BALL_GIVEN, TohjoFalls_GiovanniRoom_EventScript_OakKurtHint
    msgbox TohjoFalls_GiovanniRoom_Text_GSBallFound, MSGBOX_DEFAULT
    giveitem ITEM_GS_BALL
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_GIOVANNI_GS_BALL_GIVEN
TohjoFalls_GiovanniRoom_EventScript_OakKurtHint:
    msgbox TohjoFalls_GiovanniRoom_Text_OakKurtHint, MSGBOX_DEFAULT
    release
    end

TohjoFalls_GiovanniRoom_EventScript_OakAfterScene:
    call TohjoFalls_GiovanniRoom_EventScript_AuroraTicket
    msgbox TohjoFalls_GiovanniRoom_Text_OakAfterScene, MSGBOX_DEFAULT
    release
    end

TohjoFalls_GiovanniRoom_EventScript_Policeman::
    msgbox TohjoFalls_GiovanniRoom_Text_Policeman, MSGBOX_NPC
    end

TohjoFalls_GiovanniRoom_EventScript_TryScene::
    goto_if_unset FLAG_ILEX_SHINY_CELEBI_CAUGHT, TohjoFalls_GiovanniRoom_EventScript_NoScene
    goto_if_set FLAG_TOHJO_GIOVANNI_DEFEATED, TohjoFalls_GiovanniRoom_EventScript_NoScene
TohjoFalls_GiovanniRoom_EventScript_Scene:
    lockall
    setvar VAR_TEMP_0, 1
    msgbox TohjoFalls_GiovanniRoom_Text_TimeTravel, MSGBOX_DEFAULT
    call TohjoFalls_GiovanniRoom_EventScript_AnimateCelebiFollower
    fadescreen FADE_TO_WHITE
    playse SE_M_TELEPORT
    waitse
    setflag FLAG_TEMP_2
    removeobject LOCALID_TOHJO_OAK
    removeobject LOCALID_TOHJO_POLICEMAN
    clearflag FLAG_TEMP_3
    addobject LOCALID_TOHJO_GIOVANNI
    playbgm MUS_HG_RADIO_ROCKET, TRUE
    fadescreen FADE_FROM_WHITE
    msgbox TohjoFalls_GiovanniRoom_Text_Broadcast, MSGBOX_DEFAULT
    turnobject LOCALID_TOHJO_GIOVANNI, DIR_SOUTH
    turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
    msgbox TohjoFalls_GiovanniRoom_Text_Giovanni, MSGBOX_DEFAULT
    setvar VAR_LAST_TALKED, LOCALID_TOHJO_GIOVANNI
    trainerbattle_no_intro TRAINER_TOHJO_GIOVANNI, TohjoFalls_GiovanniRoom_Text_Defeat
    playbgm MUS_HG_RADIO_ROCKET, TRUE
    msgbox TohjoFalls_GiovanniRoom_Text_After, MSGBOX_DEFAULT
    fadescreen FADE_TO_BLACK
    setflag FLAG_TOHJO_GIOVANNI_DEFEATED
    setflag FLAG_TEMP_3
    removeobject LOCALID_TOHJO_GIOVANNI
    playse SE_EXIT
    fadescreen FADE_FROM_BLACK
    call TohjoFalls_GiovanniRoom_EventScript_AnimateCelebiFollower
    fadescreen FADE_TO_WHITE
    playse SE_M_TELEPORT
    waitse
    clearflag FLAG_TEMP_2
    addobject LOCALID_TOHJO_OAK
    addobject LOCALID_TOHJO_POLICEMAN
    fadedefaultbgm
    fadescreen FADE_FROM_WHITE
    call TohjoFalls_GiovanniRoom_EventScript_AuroraTicket
    releaseall
    end

TohjoFalls_GiovanniRoom_EventScript_AnimateCelebiFollower:
    specialvar VAR_RESULT, IsShinyCelebiFollowing
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_NopReturn
    applymovement OBJ_EVENT_ID_FOLLOWER, TohjoFalls_GiovanniRoom_Movement_Celebi
    waitmovement OBJ_EVENT_ID_FOLLOWER
    return

TohjoFalls_GiovanniRoom_EventScript_AuroraTicket:
    checkitem ITEM_AURORA_TICKET
    goto_if_eq VAR_RESULT, TRUE, TohjoFalls_GiovanniRoom_EventScript_EnableBirthIsland
    additem ITEM_AURORA_TICKET
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_BagIsFull
    msgbox TohjoFalls_GiovanniRoom_Text_OakAuroraTicket, MSGBOX_DEFAULT
    msgreceiveditem TohjoFalls_GiovanniRoom_Text_ReceivedAuroraTicket, ITEM_AURORA_TICKET, 1, MUS_RG_OBTAIN_KEY_ITEM
TohjoFalls_GiovanniRoom_EventScript_EnableBirthIsland:
    setflag FLAG_ENABLE_SHIP_BIRTH_ISLAND
    setflag FLAG_RECEIVED_AURORA_TICKET
    return

TohjoFalls_GiovanniRoom_EventScript_NoScene:
    end

TohjoFalls_GiovanniRoom_Movement_Celebi:
    jump_in_place_up
    jump_in_place_up
    step_end

TohjoFalls_GiovanniRoom_Text_GSBallFound:
    .string "OAK: RED! I found this strange\n"
    .string "BALL while searching the cave.$"

TohjoFalls_GiovanniRoom_Text_OakKurtHint:
    .string "Ask KURT in AZALEA TOWN about\n"
    .string "the GS BALL. He may know what\l"
    .string "to do with it.$"

TohjoFalls_GiovanniRoom_Text_Policeman:
    .string "He must have been here recently.\n"
    .string "There are signs of a battle.$"

TohjoFalls_GiovanniRoom_Text_TimeTravel:
    .string "CELEBI is taking you forward\n"
    .string "in time!$"

TohjoFalls_GiovanniRoom_Text_Broadcast:
    .string "RADIO: This is TEAM ROCKET!\p"
    .string "After two years, we're back on\n"
    .string "FIVE ISLAND.\p"
    .string "GIOVANNI, can you hear us?$"

TohjoFalls_GiovanniRoom_Text_Giovanni:
    .string "That broadcast was meant for me.\p"
    .string "They're waiting on FIVE ISLAND.\n"
    .string "Do you mean to stand in my way?$"

TohjoFalls_GiovanniRoom_Text_Defeat:
    .string "How did you defeat me again?$"

TohjoFalls_GiovanniRoom_Text_After:
    .string "Two years of training, and I\n"
    .string "still couldn't change the outcome.\p"
    .string "TEAM ROCKET will have to go on\n"
    .string "without me.$"

TohjoFalls_GiovanniRoom_Text_OakAuroraTicket:
    .string "OAK: RED, you're back!\p"
    .string "Take this AURORA TICKET. It will\n"
    .string "get you to BIRTH ISLAND.$"

TohjoFalls_GiovanniRoom_Text_ReceivedAuroraTicket:
    .string "{PLAYER} received the\n"
    .string "AURORA TICKET!$"

TohjoFalls_GiovanniRoom_Text_OakAfterScene:
    .string "The ferry from VERMILION CITY\n"
    .string "can take you to BIRTH ISLAND.$"
