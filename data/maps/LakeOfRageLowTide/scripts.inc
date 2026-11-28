@ Johto V4: LakeOfRageLowTide, geografia; nessuna storia o NPC
LakeOfRageLowTide_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, LakeOfRageLowTide_OnTransition
    map_script MAP_SCRIPT_ON_LOAD, LakeOfRage_OnLoad
    .byte 0

LakeOfRageLowTide_OnTransition:
    setflag FLAG_VISITED_JOHTO_LAKE_OF_RAGE
    end
