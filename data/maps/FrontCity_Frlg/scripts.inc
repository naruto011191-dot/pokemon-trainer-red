FrontCity_Frlg_MapScripts::
        .byte 0

FrontCity_EventScript_Woman::
        msgbox FrontCity_Text_Woman, MSGBOX_NPC
        end

FrontCity_EventScript_OldMan1::
        msgbox FrontCity_Text_OldMan1, MSGBOX_NPC
        end

FrontCity_EventScript_Sailor::
        msgbox FrontCity_Text_Sailor, MSGBOX_NPC
        end

FrontCity_EventScript_FerrySailor::
        lock
        faceplayer
        message FrontCity_Text_FerrySailor
        waitmessage
        multichoice 13, 6, MULTI_SEAGALLOP_VERMILION, FALSE
        switch VAR_RESULT
        case 0, FrontCity_EventScript_SailToVermilion
        case 1, FrontCity_EventScript_CancelFerry
        case MULTI_B_PRESSED, FrontCity_EventScript_CancelFerry
        end

FrontCity_EventScript_SailToVermilion::
        closemessage
        fadescreen FADE_TO_BLACK
        warp MAP_SSANNE_1F_CORRIDOR, 19, 2
        waitstate
        end

FrontCity_EventScript_CancelFerry::
        closemessage
        release
        end

FrontCity_EventScript_OldMan2::
        msgbox FrontCity_Text_OldMan2, MSGBOX_NPC
        end

FrontCity_EventScript_CitySign::
        msgbox FrontCity_Text_CitySign, MSGBOX_SIGN
        end

FrontCity_EventScript_GymSign::
        msgbox FrontCity_Text_GymSign, MSGBOX_SIGN
        end

FrontCity_EventScript_HarborSign::
        msgbox FrontCity_Text_HarborSign, MSGBOX_SIGN
        end

FrontCity_EventScript_BlockGymExit::
        lockall
        applymovement 2, FrontCity_Movement_OldManFaceDown
        waitmovement 0
        msgbox FrontCity_Text_GymChallengersWaiting
        closemessage
        applymovement OBJ_EVENT_ID_PLAYER, FrontCity_Movement_PlayerWalkLeft
        waitmovement 0
        releaseall
        end

FrontCity_Movement_OldManFaceDown::
        face_down
        step_end

FrontCity_Movement_PlayerWalkLeft::
        walk_left
        step_end

FrontCity_Text_GymChallengersWaiting:
        .string "Hey! Where are you going?\n"
        .string "You have challengers waiting for you!$"

FrontCity_EventScript_BlockNorthExit::
        lockall
        applymovement 1, FrontCity_Movement_WomanFaceLeft
        waitmovement 0
        msgbox FrontCity_Text_FansWaiting
        closemessage
        applymovement OBJ_EVENT_ID_PLAYER, FrontCity_Movement_PlayerWalkDown
        waitmovement 0
        releaseall
        end

FrontCity_Movement_WomanFaceLeft::
        face_left
        step_end

FrontCity_Movement_PlayerWalkDown::
        walk_down
        step_end

FrontCity_Text_FansWaiting:
        .string "Gym Leader, where are you going?\n"
        .string "Your fans are waiting for you!$"
