Route26_House1_MapScripts::
    .byte 0

Route26_House1_EventScript_HealWoman::
    lock
    faceplayer
    specialvar VAR_RESULT, CalculatePlayerPartyCount
    goto_if_eq VAR_RESULT, 0, Route26_House1_EventScript_NoPokemon
    msgbox Route26_Text_HealHouseRest, MSGBOX_DEFAULT
    closemessage
    call Common_EventScript_OutOfCenterPartyHeal
    msgbox Route26_Text_HealHouseKeepAtIt, MSGBOX_DEFAULT
    release
    end

Route26_House1_EventScript_NoPokemon:
    msgbox Route26_House1_Text_NoPokemon, MSGBOX_DEFAULT
    release
    end
