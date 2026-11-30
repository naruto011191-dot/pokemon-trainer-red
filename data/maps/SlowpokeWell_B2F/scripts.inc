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
    goto_if_unset FLAG_AZALEA_SQUAD_QUEST_STARTED, SlowpokeWell_B2F_EventScript_SquadEnd
    lock
    faceplayer
    goto_if_set FLAG_SLOWPOKE_WELL_SQUAD_REUNITED, SlowpokeWell_B2F_EventScript_SquadThanks
    goto_if_unset FLAG_SLOWPOKE_WELL_SQUAD_STARTED, SlowpokeWell_B2F_EventScript_SquadStart
    goto_if_unset FLAG_SLOWPOKE_WELL_SQUAD_FOUND_ONE, SlowpokeWell_B2F_EventScript_SquadReminder
    goto_if_unset FLAG_SLOWPOKE_WELL_SQUAD_FOUND_TWO, SlowpokeWell_B2F_EventScript_SquadReminder
    setflag FLAG_SLOWPOKE_WELL_SQUAD_REUNITED

SlowpokeWell_B2F_EventScript_SquadThanks:
    msgbox SlowpokeWell_B2F_Text_SquadThanks, MSGBOX_DEFAULT
    release
SlowpokeWell_B2F_EventScript_SquadEnd:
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

SlowpokeWell_B2F_Text_SquadStart:
    .string "My brother sent you? I'm fine.\p"
    .string "But two of my SQUIRTLE are still\n"
    .string "on the floor above us.\p"
    .string "Could you find them both and\n"
    .string "come back to tell me?$"

SlowpokeWell_B2F_Text_SquadReminder:
    .string "Both SQUIRTLE are one floor up.\n"
    .string "Please check on them both!$"

SlowpokeWell_B2F_Text_SquadThanks:
    .string "Thanks for finding my SQUIRTLE!\p"
    .string "I'll let my brother know we're\n"
    .string "all safe.$"
