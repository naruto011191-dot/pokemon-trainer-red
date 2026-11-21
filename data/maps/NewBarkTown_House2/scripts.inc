NewBarkTown_House2_MapScripts::
    .byte 0

NewBarkTown_House2_EventScript_FriendshipRater::
    lock
    faceplayer
    specialvar VAR_RESULT, GetElmHouseFriendshipScore
    goto_if_eq VAR_RESULT, 0xFFFF, NewBarkTown_House2_EventScript_NoPokemon
    goto_if_ge VAR_RESULT, FRIENDSHIP_150_TO_199, NewBarkTown_House2_EventScript_HighFriendship
    call_if_eq VAR_0x8004, TRUE, NewBarkTown_House2_EventScript_QuestionReaction
    msgbox NewBarkTown_House2_Text_LowFriendship, MSGBOX_DEFAULT
    release
    end

NewBarkTown_House2_EventScript_HighFriendship:
    call_if_eq VAR_0x8004, TRUE, NewBarkTown_House2_EventScript_HeartReaction
    msgbox NewBarkTown_House2_Text_HighFriendship, MSGBOX_DEFAULT
    release
    end

NewBarkTown_House2_EventScript_NoPokemon:
    msgbox NewBarkTown_House2_Text_NoPokemon, MSGBOX_DEFAULT
    release
    end

NewBarkTown_House2_EventScript_QuestionReaction:
    playfirstmoncry
    applymovement OBJ_EVENT_ID_FOLLOWER, FollowerLookAway
    waitmovement OBJ_EVENT_ID_FOLLOWER
    applymovement OBJ_EVENT_ID_FOLLOWER, Common_Movement_QuestionMark
    waitmovement OBJ_EVENT_ID_FOLLOWER
    return

NewBarkTown_House2_EventScript_HeartReaction:
    playfirstmoncry
    applymovement OBJ_EVENT_ID_FOLLOWER, FollowerDance
    waitmovement OBJ_EVENT_ID_FOLLOWER
    applymovement OBJ_EVENT_ID_FOLLOWER, ContestHall_Movement_Heart
    waitmovement OBJ_EVENT_ID_FOLLOWER
    return
