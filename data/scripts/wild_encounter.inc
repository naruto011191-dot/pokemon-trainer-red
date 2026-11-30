InteractWithOverworldWildEncounter::
    lock
    overworldwildencounterapproach
    applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
    facetogether
    getoverworldwildencounterspecies VAR_0x8005
    playmoncry VAR_0x8005, CRY_MODE_DOUBLES
    waitmoncry
    tryoverworldwildencounter
    waitstate
    end

EventScript_WildZoneSwarmAnnouncement::
    lockall
    msgbox WildZoneSwarm_Text_Announcement, MSGBOX_DEFAULT
    releaseall
    end

WildZoneSwarm_Text_Announcement:
    .string "A swarm of {STR_VAR_1}\n"
    .string "was spotted in {STR_VAR_2}!$"

