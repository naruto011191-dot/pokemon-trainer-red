.set LOCALID_TOHJO_GIOVANNI, 1

TohjoFalls_GiovanniRoom_MapScripts::
    .byte 0

TohjoFalls_GiovanniRoom_EventScript_Giovanni::
    lock
    faceplayer
    goto_if_set FLAG_GIOVANNI_GS_BALL_GIVEN, TohjoFalls_GiovanniRoom_EventScript_CheckFollower
    msgbox TohjoFalls_GiovanniRoom_Text_Gift, MSGBOX_DEFAULT
    giveitem ITEM_GS_BALL
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_GIOVANNI_GS_BALL_GIVEN
    release
    end

TohjoFalls_GiovanniRoom_EventScript_CheckFollower:
    goto_if_unset FLAG_ILEX_SHINY_CELEBI_CAUGHT, TohjoFalls_GiovanniRoom_EventScript_Training
    specialvar VAR_RESULT, IsShinyCelebiFollowing
    goto_if_eq VAR_RESULT, TRUE, TohjoFalls_GiovanniRoom_EventScript_Scene
TohjoFalls_GiovanniRoom_EventScript_Training:
    msgbox TohjoFalls_GiovanniRoom_Text_Training, MSGBOX_DEFAULT
    release
    end

TohjoFalls_GiovanniRoom_EventScript_TryScene::
    goto_if_unset FLAG_ILEX_SHINY_CELEBI_CAUGHT, TohjoFalls_GiovanniRoom_EventScript_NoScene
    goto_if_set FLAG_TOHJO_GIOVANNI_DEFEATED, TohjoFalls_GiovanniRoom_EventScript_NoScene
    specialvar VAR_RESULT, IsShinyCelebiFollowing
    goto_if_eq VAR_RESULT, FALSE, TohjoFalls_GiovanniRoom_EventScript_NoScene
TohjoFalls_GiovanniRoom_EventScript_Scene:
    lockall
    setvar VAR_TEMP_0, 1
    applymovement OBJ_EVENT_ID_FOLLOWER, TohjoFalls_GiovanniRoom_Movement_Celebi
    waitmovement OBJ_EVENT_ID_FOLLOWER
    fadescreen FADE_TO_WHITE
    playse SE_M_TELEPORT
    waitse
    playbgm MUS_HG_RADIO_ROCKET, TRUE
    fadescreen FADE_FROM_WHITE
    msgbox TohjoFalls_GiovanniRoom_Text_Broadcast, MSGBOX_DEFAULT
    turnobject LOCALID_TOHJO_GIOVANNI, DIR_SOUTH
    turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
    msgbox TohjoFalls_GiovanniRoom_Text_PastGiovanni, MSGBOX_DEFAULT
    setvar VAR_LAST_TALKED, LOCALID_TOHJO_GIOVANNI
    trainerbattle_no_intro TRAINER_TOHJO_GIOVANNI, TohjoFalls_GiovanniRoom_Text_Defeat
    playbgm MUS_HG_RADIO_ROCKET, TRUE
    msgbox TohjoFalls_GiovanniRoom_Text_After, MSGBOX_DEFAULT
    fadescreen FADE_TO_BLACK
    setflag FLAG_TOHJO_GIOVANNI_DEFEATED
    removeobject LOCALID_TOHJO_GIOVANNI
    playse SE_EXIT
    fadescreen FADE_FROM_BLACK
    applymovement OBJ_EVENT_ID_FOLLOWER, TohjoFalls_GiovanniRoom_Movement_Celebi
    waitmovement OBJ_EVENT_ID_FOLLOWER
    fadescreen FADE_TO_WHITE
    playse SE_M_TELEPORT
    waitse
    fadedefaultbgm
    fadescreen FADE_FROM_WHITE
    releaseall
    end

TohjoFalls_GiovanniRoom_EventScript_NoScene:
    end

TohjoFalls_GiovanniRoom_Movement_Celebi:
    jump_in_place_up
    jump_in_place_up
    step_end

TohjoFalls_GiovanniRoom_Text_Gift:
    .string "You again? I'm training.\n"
    .string "Leave me alone.\p"
    .string "Here, take this and go away.$"

TohjoFalls_GiovanniRoom_Text_Training:
    .string "I'm still training. Leave me alone.$"

TohjoFalls_GiovanniRoom_Text_Broadcast:
    .string "RADIO: This is TEAM ROCKET!\p"
    .string "We've waited three years to return.\n"
    .string "GIOVANNI, can you hear us?$"

TohjoFalls_GiovanniRoom_Text_PastGiovanni:
    .string "That broadcast was meant for me.\p"
    .string "My old team is waiting in GOLDENROD.\n"
    .string "Do you mean to stand in my way?$"

TohjoFalls_GiovanniRoom_Text_Defeat:
    .string "How did you defeat me again?$"

TohjoFalls_GiovanniRoom_Text_After:
    .string "Three years of training, and I\n"
    .string "still couldn't change the outcome.\p"
    .string "TEAM ROCKET will have to go on\n"
    .string "without me.$"
