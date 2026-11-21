Route27_House_MapScripts::
    .byte 0

Route27_House_EventScript_Woman::
    lock
    faceplayer
    goto_if_set FLAG_GOT_ROUTE27_FRIENDSHIP_GIFT, Route27_House_EventScript_AfterGift
    specialvar VAR_RESULT, CalculatePlayerPartyCount
    goto_if_eq VAR_RESULT, 0, Route27_House_EventScript_NoPokemon
    msgbox SandstormHouse_Text_Woman1, MSGBOX_DEFAULT
    specialvar VAR_RESULT, GetLeadMonFriendshipScore
    goto_if_ge VAR_RESULT, FRIENDSHIP_150_TO_199, Route27_House_EventScript_GiveCandy
    msgbox SandstormHouse_Text_DisloyalMon, MSGBOX_DEFAULT
    release
    end

Route27_House_EventScript_GiveCandy:
    msgbox SandstormHouse_Text_LoyalMon, MSGBOX_DEFAULT
    giveitem ITEM_RARE_CANDY
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_GOT_ROUTE27_FRIENDSHIP_GIFT
    goto Route27_House_EventScript_AfterGift

Route27_House_EventScript_AfterGift:
    msgbox Route27_House_Text_AfterGift, MSGBOX_DEFAULT
    release
    end

Route27_House_EventScript_NoPokemon:
    msgbox Route27_House_Text_NoPokemon, MSGBOX_DEFAULT
    release
    end
