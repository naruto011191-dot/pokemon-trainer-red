FrontCity_PokemonCenter_1F_Frlg_MapScripts::
        map_script MAP_SCRIPT_ON_TRANSITION, FrontCity_PokemonCenter_1F_OnTransition
        map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
        .byte 0

FrontCity_PokemonCenter_1F_OnTransition::
        setrespawn HEAL_LOCATION_FRONT_CITY
        end

FrontCity_PokemonCenter_1F_EventScript::
        msgbox FrontCity_PokemonCenter_1F_Text_BattleAreaClosed, MSGBOX_NPC
        end
