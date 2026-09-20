CeladonCity_PokemonCenter_2F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CableClub_OnFrame_Frlg
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, CableClub_OnWarp_Frlg
	map_script MAP_SCRIPT_ON_LOAD, CableClub_OnLoad_Frlg
	map_script MAP_SCRIPT_ON_TRANSITION, CableClub_OnTransition_Frlg
	.byte 0

@ The below 3 are unused and leftover from RS
CeladonCity_PokemonCenter_2F_EventScript_Colosseum::
	call CableClub_EventScript_Colosseum_Frlg
	end

CeladonCity_PokemonCenter_2F_EventScript_TradeCenter::
	call CableClub_EventScript_TradeCenter_Frlg
	end

CeladonCity_PokemonCenter_2F_EventScript_RecordCorner::
	call CableClub_EventScript_RecordCorner_Frlg
	end

CeladonCity_PokemonCenter_2F_EventScript_TrainerSelector::
        special Debug_ShowTrainerBattleMenu
        end


CeladonCity_PokemonCenter_2F_Frlg_EventScript_TimeCapsule::
        lock
        faceplayer
        goto_if_eq VAR_TIME_CAPSULE_STATE, 0, CeladonCity_PokemonCenter_2F_Frlg_EventScript_TimeCapsuleLocked
        msgbox CeladonCity_PokemonCenter_2F_Frlg_Text_TimeCapsuleEnter, MSGBOX_DEFAULT
        closemessage
        setdynamicwarp MAP_CELADON_CITY_POKEMON_CENTER_2F, 255, 9, 4
        warp MAP_BATTLE_COLOSSEUM_2P_FRLG, 6, 8
        waitstate
        release
        end

CeladonCity_PokemonCenter_2F_Frlg_EventScript_TimeCapsuleLocked::
        msgbox CeladonCity_PokemonCenter_2F_Frlg_Text_TimeCapsuleLocked, MSGBOX_DEFAULT
        release
        end

CeladonCity_PokemonCenter_2F_Frlg_Text_TimeCapsuleEnter::
        .string "The TIME CAPSULE is ready.\p"
        .string "Please, step inside.$"

CeladonCity_PokemonCenter_2F_Frlg_Text_TimeCapsuleLocked::
        .string "I'm sorry.\p"
        .string "This facility isn't available\n"
        .string "yet.$"
