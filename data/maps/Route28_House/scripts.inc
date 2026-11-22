Route28_House_MapScripts::
    .byte 0

Route28House_EventScript_Celebrity::
    lock
    faceplayer
    goto_if_set FLAG_GOT_ROUTE28_CELEBRITY_GIFT, Route28House_EventScript_CelebrityAfter
    msgbox Route28House_Text_Celebrity1, MSGBOX_DEFAULT
    giveitem ITEM_RARE_CANDY
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_GOT_ROUTE28_CELEBRITY_GIFT

Route28House_EventScript_CelebrityAfter:
    msgbox Route28House_Text_Celebrity2, MSGBOX_DEFAULT
    release
    end
