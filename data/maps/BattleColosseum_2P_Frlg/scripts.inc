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
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_ne VAR_RESULT, B_OUTCOME_WON, BattleColosseum_2P_Frlg_EventScript_FinishBattle
        incrementgamestat GAME_STAT_LINK_BATTLE_WINS
        special ColosseumRewards_AddWin
BattleColosseum_2P_Frlg_EventScript_FinishBattle::
        releaseall
        end
