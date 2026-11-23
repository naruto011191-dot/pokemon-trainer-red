CliffEdgeGate_MapScripts::
    .byte 0

CliffEdgeGate_EventScript_Wooper::
    lock
    faceplayer
    playmoncry SPECIES_WOOPER, CRY_MODE_NORMAL
    msgbox CliffEdgeGate_Text_Wooper, MSGBOX_DEFAULT
    waitmoncry
    release
    end

CliffEdgeGate_EventScript_Quagsire::
    lock
    faceplayer
    playmoncry SPECIES_QUAGSIRE, CRY_MODE_NORMAL
    msgbox CliffEdgeGate_Text_Quagsire, MSGBOX_DEFAULT
    waitmoncry
    release
    end
