@ Johto V4: SlowpokeWell_B1F, geografia; nessuna storia o NPC
SlowpokeWell_B1F_MapScripts::
    .byte 0

SlowpokeWell_B1F_EventScript_SquadOne::
    goto_if_unset FLAG_AZALEA_SQUAD_QUEST_STARTED, SlowpokeWell_B1F_EventScript_SquadIdle
    goto_if_unset FLAG_SLOWPOKE_WELL_SQUAD_STARTED, SlowpokeWell_B1F_EventScript_SquadIdle
    lock
    faceplayer
    setflag FLAG_SLOWPOKE_WELL_SQUAD_FOUND_ONE
    goto SlowpokeWell_B1F_EventScript_SquadFound

SlowpokeWell_B1F_EventScript_SquadTwo::
    goto_if_unset FLAG_AZALEA_SQUAD_QUEST_STARTED, SlowpokeWell_B1F_EventScript_SquadIdle
    goto_if_unset FLAG_SLOWPOKE_WELL_SQUAD_STARTED, SlowpokeWell_B1F_EventScript_SquadIdle
    lock
    faceplayer
    setflag FLAG_SLOWPOKE_WELL_SQUAD_FOUND_TWO
    goto SlowpokeWell_B1F_EventScript_SquadFound

SlowpokeWell_B1F_EventScript_SquadIdle:
    end

SlowpokeWell_B1F_EventScript_SquadFound:
    playmoncry SPECIES_SQUIRTLE, CRY_MODE_NORMAL
    msgbox SlowpokeWell_B1F_Text_SquadFound, MSGBOX_DEFAULT
    waitmoncry
    release
    end

SlowpokeWell_B1F_Text_SquadFound:
    .string "SQUIRTLE looks ready to head\n"
    .string "back to its squad.$"
