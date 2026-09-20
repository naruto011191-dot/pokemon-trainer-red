BattleColosseum_2P_Frlg_MapScripts::
        map_script MAP_SCRIPT_ON_LOAD, BattleColosseum_2P_Frlg_OnLoad
        .byte 0

BattleColosseum_2P_Frlg_OnLoad::
        special Colosseum_SelectChallenger
        end

BattleColosseum_2P_Frlg_EventScript_Battle::
        lockall
        special Colosseum_PrepareBattle
        dotrainerbattle
        releaseall
        end
