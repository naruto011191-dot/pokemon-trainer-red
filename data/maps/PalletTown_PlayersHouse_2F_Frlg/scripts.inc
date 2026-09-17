PalletTown_PlayersHouse_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_PlayersHouse_2F_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PalletTown_PlayersHouse_2F_OnWarp
	.byte 0

PalletTown_PlayersHouse_2F_OnTransition::
	call_if_eq VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, PalletTown_PlayersHouse_2F_EventScript_SetRespawn
	call PalletTown_PlayersHouse_2F_EventScript_UpdateMeltan
	end

PalletTown_PlayersHouse_2F_EventScript_UpdateMeltan::
        setflag FLAG_HIDE_PLAYERS_HOUSE_MELTAN
        goto_if_lt VAR_MAP_SCENE_ONE_ISLAND_POKEMON_CENTER_1F, 5, PalletTown_PlayersHouse_2F_EventScript_UpdateMeltanReturn
        goto_if_set FLAG_DEFEATED_PLAYERS_HOUSE_MELTAN, PalletTown_PlayersHouse_2F_EventScript_UpdateMeltanReturn
        clearflag FLAG_HIDE_PLAYERS_HOUSE_MELTAN

PalletTown_PlayersHouse_2F_EventScript_UpdateMeltanReturn::
        return


PalletTown_PlayersHouse_2F_EventScript_SetRespawn::
	setrespawn HEAL_LOCATION_PALLET_TOWN
	return

PalletTown_PlayersHouse_2F_OnWarp::
	map_script_2 VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, PalletTown_PlayersHouse_2F_FirstWarpIn
	.2byte 0

PalletTown_PlayersHouse_2F_FirstWarpIn::
	turnobject LOCALID_PLAYER, DIR_NORTH
	setvar VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 1
	end

PalletTown_PlayersHouse_2F_EventScript_Meltan::
        lock
        faceplayer
        msgbox PalletTown_PlayersHouse_2F_Text_Meltan, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, PalletTown_PlayersHouse_2F_EventScript_MeltanEnd
        setwildbattle SPECIES_MELTAN, 50
        special BattleSetup_StartLegendaryBattle
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, PalletTown_PlayersHouse_2F_EventScript_MeltanDefeated
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, PalletTown_PlayersHouse_2F_EventScript_MeltanDefeated
        goto PalletTown_PlayersHouse_2F_EventScript_MeltanEnd

PalletTown_PlayersHouse_2F_EventScript_MeltanDefeated::
        setflag FLAG_DEFEATED_PLAYERS_HOUSE_MELTAN
        setflag FLAG_HIDE_PLAYERS_HOUSE_MELTAN
        removeobject LOCALID_MELTAN
        release
        end

PalletTown_PlayersHouse_2F_EventScript_MeltanEnd::
        release
        end

PalletTown_PlayersHouse_2F_EventScript_NES::
	msgbox PalletTown_PlayersHouse_2F_Text_PlayedWithNES, MSGBOX_SIGN
	end

PalletTown_PlayersHouse_2F_EventScript_Sign::
	msgbox PalletTown_PlayersHouse_2F_Text_PressLRForHelp, MSGBOX_SIGN
	end

PalletTown_PlayersHouse_2F_EventScript_Doll::
        msgbox PalletTown_PlayersHouse_2F_Text_Doll
        release
        end

PalletTown_PlayersHouse_2F_Text_Meltan::
        .string "Meltan is staring curiously at you.\p"
        .string "Approach it?$"

PalletTown_PlayersHouse_2F_Text_PlayedWithNES::
	.string "{PLAYER} played with the NES.\p"
	.string "…Okay!\n"
	.string "It's time to go!$"

PalletTown_PlayersHouse_2F_Text_PressLRForHelp::
	.string "It's a clipboard notice…\p"
	.string "If you want a pokemon to follow you…\n"
	.string "Press the L for toggle mode!$"

PalletTown_PlayersHouse_2F_Text_Doll::
        .string "Just a doll!$"
