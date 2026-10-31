PalletTown_PlayersHouse_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_PlayersHouse_2F_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PalletTown_PlayersHouse_2F_OnWarp
	.byte 0

PalletTown_PlayersHouse_2F_OnTransition::
	call_if_eq VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 0, PalletTown_PlayersHouse_2F_EventScript_SetRespawn
	call PalletTown_PlayersHouse_2F_EventScript_UpdateMeltan
	call SecretBase_EventScript_SetDecorationFlags
	setvar VAR_SECRET_BASE_INITIALIZED, 0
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
	map_script_2 VAR_SECRET_BASE_INITIALIZED, 0, SecretBase_EventScript_InitDecorations
	.2byte 0

PalletTown_PlayersHouse_2F_FirstWarpIn::
	turnobject LOCALID_PLAYER, DIR_NORTH
	setvar VAR_MAP_SCENE_PALLET_TOWN_PLAYERS_HOUSE_2F, 1
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 0
	special InitSecretBaseDecorationSprites
	setvar VAR_SECRET_BASE_INITIALIZED, 1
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
    goto_if_eq VAR_FACING, DIR_SOUTH, PalletTown_PlayersHouse_2F_EventScript_NESWrongSide
    msgbox PalletTown_PlayersHouse_2F_Text_PlayedWithNES, MSGBOX_SIGN
    end

PalletTown_PlayersHouse_2F_EventScript_NESWrongSide::
    msgbox PalletTown_PlayersHouse_2F_Text_NESWrongSide, MSGBOX_SIGN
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

PalletTown_PlayersHouse_2F_UnlockDecorations::
    checkdecor DECOR_PICHU_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_076
    checkdecorspace DECOR_PICHU_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_076
    adddecoration DECOR_PICHU_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_076::
    checkdecor DECOR_PIKACHU_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_077
    checkdecorspace DECOR_PIKACHU_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_077
    adddecoration DECOR_PIKACHU_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_077::
    checkdecor DECOR_MARILL_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_078
    checkdecorspace DECOR_MARILL_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_078
    adddecoration DECOR_MARILL_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_078::
    checkdecor DECOR_TOGEPI_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_079
    checkdecorspace DECOR_TOGEPI_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_079
    adddecoration DECOR_TOGEPI_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_079::
    checkdecor DECOR_CYNDAQUIL_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_080
    checkdecorspace DECOR_CYNDAQUIL_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_080
    adddecoration DECOR_CYNDAQUIL_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_080::
    checkdecor DECOR_CHIKORITA_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_081
    checkdecorspace DECOR_CHIKORITA_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_081
    adddecoration DECOR_CHIKORITA_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_081::
    checkdecor DECOR_TOTODILE_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_082
    checkdecorspace DECOR_TOTODILE_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_082
    adddecoration DECOR_TOTODILE_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_082::
    checkdecor DECOR_JIGGLYPUFF_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_083
    checkdecorspace DECOR_JIGGLYPUFF_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_083
    adddecoration DECOR_JIGGLYPUFF_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_083::
    checkdecor DECOR_MEOWTH_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_084
    checkdecorspace DECOR_MEOWTH_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_084
    adddecoration DECOR_MEOWTH_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_084::
    checkdecor DECOR_CLEFAIRY_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_085
    checkdecorspace DECOR_CLEFAIRY_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_085
    adddecoration DECOR_CLEFAIRY_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_085::
    checkdecor DECOR_DITTO_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_086
    checkdecorspace DECOR_DITTO_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_086
    adddecoration DECOR_DITTO_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_086::
    checkdecor DECOR_SMOOCHUM_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_087
    checkdecorspace DECOR_SMOOCHUM_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_087
    adddecoration DECOR_SMOOCHUM_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_087::
    checkdecor DECOR_TREECKO_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_088
    checkdecorspace DECOR_TREECKO_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_088
    adddecoration DECOR_TREECKO_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_088::
    checkdecor DECOR_TORCHIC_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_089
    checkdecorspace DECOR_TORCHIC_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_089
    adddecoration DECOR_TORCHIC_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_089::
    checkdecor DECOR_MUDKIP_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_090
    checkdecorspace DECOR_MUDKIP_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_090
    adddecoration DECOR_MUDKIP_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_090::
    checkdecor DECOR_DUSKULL_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_091
    checkdecorspace DECOR_DUSKULL_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_091
    adddecoration DECOR_DUSKULL_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_091::
    checkdecor DECOR_WYNAUT_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_092
    checkdecorspace DECOR_WYNAUT_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_092
    adddecoration DECOR_WYNAUT_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_092::
    checkdecor DECOR_BALTOY_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_093
    checkdecorspace DECOR_BALTOY_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_093
    adddecoration DECOR_BALTOY_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_093::
    checkdecor DECOR_KECLEON_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_094
    checkdecorspace DECOR_KECLEON_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_094
    adddecoration DECOR_KECLEON_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_094::
    checkdecor DECOR_AZURILL_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_095
    checkdecorspace DECOR_AZURILL_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_095
    adddecoration DECOR_AZURILL_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_095::
    checkdecor DECOR_SKITTY_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_096
    checkdecorspace DECOR_SKITTY_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_096
    adddecoration DECOR_SKITTY_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_096::
    checkdecor DECOR_SWABLU_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_097
    checkdecorspace DECOR_SWABLU_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_097
    adddecoration DECOR_SWABLU_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_097::
    checkdecor DECOR_GULPIN_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_098
    checkdecorspace DECOR_GULPIN_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_098
    adddecoration DECOR_GULPIN_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_098::
    checkdecor DECOR_LOTAD_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_099
    checkdecorspace DECOR_LOTAD_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_099
    adddecoration DECOR_LOTAD_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_099::
    checkdecor DECOR_SEEDOT_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_100
    checkdecorspace DECOR_SEEDOT_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_100
    adddecoration DECOR_SEEDOT_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_100::
    checkdecor DECOR_PIKA_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_101
    checkdecorspace DECOR_PIKA_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_101
    adddecoration DECOR_PIKA_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_101::
    checkdecor DECOR_ROUND_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_102
    checkdecorspace DECOR_ROUND_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_102
    adddecoration DECOR_ROUND_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_102::
    checkdecor DECOR_KISS_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_103
    checkdecorspace DECOR_KISS_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_103
    adddecoration DECOR_KISS_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_103::
    checkdecor DECOR_ZIGZAG_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_104
    checkdecorspace DECOR_ZIGZAG_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_104
    adddecoration DECOR_ZIGZAG_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_104::
    checkdecor DECOR_SPIN_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_105
    checkdecorspace DECOR_SPIN_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_105
    adddecoration DECOR_SPIN_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_105::
    checkdecor DECOR_DIAMOND_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_106
    checkdecorspace DECOR_DIAMOND_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_106
    adddecoration DECOR_DIAMOND_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_106::
    checkdecor DECOR_BALL_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_107
    checkdecorspace DECOR_BALL_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_107
    adddecoration DECOR_BALL_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_107::
    checkdecor DECOR_GRASS_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_108
    checkdecorspace DECOR_GRASS_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_108
    adddecoration DECOR_GRASS_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_108::
    checkdecor DECOR_FIRE_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_109
    checkdecorspace DECOR_FIRE_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_109
    adddecoration DECOR_FIRE_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_109::
    checkdecor DECOR_WATER_CUSHION
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_110
    checkdecorspace DECOR_WATER_CUSHION
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_110
    adddecoration DECOR_WATER_CUSHION
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_110::
    checkdecor DECOR_SNORLAX_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_111
    checkdecorspace DECOR_SNORLAX_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_111
    adddecoration DECOR_SNORLAX_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_111::
    checkdecor DECOR_RHYDON_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_112
    checkdecorspace DECOR_RHYDON_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_112
    adddecoration DECOR_RHYDON_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_112::
    checkdecor DECOR_LAPRAS_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_113
    checkdecorspace DECOR_LAPRAS_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_113
    adddecoration DECOR_LAPRAS_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_113::
    checkdecor DECOR_VENUSAUR_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_114
    checkdecorspace DECOR_VENUSAUR_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_114
    adddecoration DECOR_VENUSAUR_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_114::
    checkdecor DECOR_CHARIZARD_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_115
    checkdecorspace DECOR_CHARIZARD_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_115
    adddecoration DECOR_CHARIZARD_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_115::
    checkdecor DECOR_BLASTOISE_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_116
    checkdecorspace DECOR_BLASTOISE_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_116
    adddecoration DECOR_BLASTOISE_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_116::
    checkdecor DECOR_WAILMER_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_117
    checkdecorspace DECOR_WAILMER_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_117
    adddecoration DECOR_WAILMER_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_117::
    checkdecor DECOR_REGIROCK_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_118
    checkdecorspace DECOR_REGIROCK_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_118
    adddecoration DECOR_REGIROCK_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_118::
    checkdecor DECOR_REGICE_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_119
    checkdecorspace DECOR_REGICE_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_119
    adddecoration DECOR_REGICE_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_119::
    checkdecor DECOR_REGISTEEL_DOLL
    goto_if_eq VAR_RESULT, TRUE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_120
    checkdecorspace DECOR_REGISTEEL_DOLL
    goto_if_eq VAR_RESULT, FALSE, PalletTown_PlayersHouse_2F_UnlockDecorations_Next_120
    adddecoration DECOR_REGISTEEL_DOLL
PalletTown_PlayersHouse_2F_UnlockDecorations_Next_120::
    return


PalletTown_PlayersHouse_2F_Text_NESWrongSide::
    .string "Oops, wrong side...$"
