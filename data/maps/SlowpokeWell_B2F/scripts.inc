SlowpokeWell_B2F_MapScripts::
    .byte 0

SlowpokeWell_EventScript_Slowking::
    lock
    faceplayer
    playmoncry SPECIES_SLOWKING, CRY_MODE_NORMAL
    msgbox SlowpokeWell_Text_Slowking, MSGBOX_DEFAULT
    waitmoncry
    release
    end

SlowpokeWell_Text_Slowking:
    .string "SLOWKING: ........................$"
