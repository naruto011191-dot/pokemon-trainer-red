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

SlowpokeWell_B2F_EventScript_SquadOrganizer::
    lock
    faceplayer
    goto_if_set FLAG_SLOWPOKE_WELL_SQUAD_RECEIVED, SlowpokeWell_B2F_EventScript_SquadReceived
    goto_if_unset FLAG_SLOWPOKE_WELL_SQUAD_STARTED, SlowpokeWell_B2F_EventScript_SquadStart
    goto_if_unset FLAG_SLOWPOKE_WELL_SQUAD_FOUND_ONE, SlowpokeWell_B2F_EventScript_SquadReminder
    goto_if_unset FLAG_SLOWPOKE_WELL_SQUAD_FOUND_TWO, SlowpokeWell_B2F_EventScript_SquadReminder
    msgbox SlowpokeWell_B2F_Text_SquadOffer, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, SlowpokeWell_B2F_EventScript_SquadLater
    givemon SPECIES_SQUIRTLE_SQUAD, 15, move1=MOVE_BITE, shinyMode=SHINY_MODE_NEVER
    goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
    setflag FLAG_SLOWPOKE_WELL_SQUAD_RECEIVED
    copyvar VAR_0x8005, VAR_RESULT
    playfanfare MUS_OBTAIN_ITEM
    message SlowpokeWell_B2F_Text_SquadGift
    waitmessage
    waitfanfare
    waitbuttonpress
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_SQUIRTLE_SQUAD
    call_if_eq VAR_0x8005, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
    release
    end

SlowpokeWell_B2F_EventScript_SquadStart:
    setflag FLAG_SLOWPOKE_WELL_SQUAD_STARTED
    msgbox SlowpokeWell_B2F_Text_SquadStart, MSGBOX_DEFAULT
    release
    end

SlowpokeWell_B2F_EventScript_SquadReminder:
    msgbox SlowpokeWell_B2F_Text_SquadReminder, MSGBOX_DEFAULT
    release
    end

SlowpokeWell_B2F_EventScript_SquadLater:
    msgbox SlowpokeWell_B2F_Text_SquadLater, MSGBOX_DEFAULT
    release
    end

SlowpokeWell_B2F_EventScript_SquadReceived:
    msgbox SlowpokeWell_B2F_Text_SquadReceived, MSGBOX_DEFAULT
    release
    end

SlowpokeWell_B2F_Text_SquadStart:
    .string "Two SQUIRTLE from my squad are\n"
    .string "still on the floor above us.\p"
    .string "Could you find them both and\n"
    .string "come back to tell me?$"

SlowpokeWell_B2F_Text_SquadReminder:
    .string "Both SQUIRTLE are one floor up.\n"
    .string "Please check on them both!$"

SlowpokeWell_B2F_Text_SquadOffer:
    .string "You found both of them! Thanks!\p"
    .string "Would you like a SQUIRTLE from\n"
    .string "the squad to join your team?$"

SlowpokeWell_B2F_Text_SquadLater:
    .string "Come back if you change your mind.$"

SlowpokeWell_B2F_Text_SquadGift:
    .string "{PLAYER} received a SQUIRTLE\n"
    .string "from the squad!$"

SlowpokeWell_B2F_Text_SquadReceived:
    .string "Take good care of our SQUIRTLE!$"
