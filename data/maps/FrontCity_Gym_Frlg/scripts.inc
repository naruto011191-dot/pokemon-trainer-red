FrontCity_Gym_Frlg_MapScripts::
        map_script MAP_SCRIPT_ON_LOAD, FrontCity_Gym_Frlg_OnLoad
        .byte 0

FrontCity_Gym_Frlg_OnLoad:
        special FrontCityGym_SelectChallenger
        end


FrontCity_Gym_EventScript_GymGuy::
        lock
        faceplayer
        message FrontCity_Gym_Text_GymGuy
        waitmessage
        goto FrontCity_Gym_EventScript_GymTypePage1


FrontCity_Gym_EventScript_GymTypePage1::
        multichoice 13, 2, MULTI_FRONT_CITY_GYM_TYPE_1, FALSE
        switch VAR_RESULT
        case 0, FrontCity_Gym_EventScript_SetTypeMixed
        case 1, FrontCity_Gym_EventScript_SetTypeNormal
        case 2, FrontCity_Gym_EventScript_SetTypeFighting
        case 3, FrontCity_Gym_EventScript_SetTypeFlying
        case 4, FrontCity_Gym_EventScript_SetTypePoison
        case 5, FrontCity_Gym_EventScript_SetTypeGround
        case 6, FrontCity_Gym_EventScript_GymTypePage2
        case MULTI_B_PRESSED, FrontCity_Gym_EventScript_GymTypeExit
        end


FrontCity_Gym_EventScript_GymTypePage2::
        multichoice 13, 2, MULTI_FRONT_CITY_GYM_TYPE_2, FALSE
        switch VAR_RESULT
        case 0, FrontCity_Gym_EventScript_SetTypeRock
        case 1, FrontCity_Gym_EventScript_SetTypeBug
        case 2, FrontCity_Gym_EventScript_SetTypeGhost
        case 3, FrontCity_Gym_EventScript_SetTypeSteel
        case 4, FrontCity_Gym_EventScript_SetTypeFire
        case 5, FrontCity_Gym_EventScript_SetTypeWater
        case 6, FrontCity_Gym_EventScript_GymTypePage3
        case MULTI_B_PRESSED, FrontCity_Gym_EventScript_GymTypeExit
        end


FrontCity_Gym_EventScript_GymTypePage3::
        multichoice 13, 1, MULTI_FRONT_CITY_GYM_TYPE_3, FALSE
        switch VAR_RESULT
        case 0, FrontCity_Gym_EventScript_SetTypeGrass
        case 1, FrontCity_Gym_EventScript_SetTypeElectric
        case 2, FrontCity_Gym_EventScript_SetTypePsychic
        case 3, FrontCity_Gym_EventScript_SetTypeIce
        case 4, FrontCity_Gym_EventScript_SetTypeDragon
        case 5, FrontCity_Gym_EventScript_SetTypeDark
        case 6, FrontCity_Gym_EventScript_SetTypeFairy
        case 7, FrontCity_Gym_EventScript_GymTypeExit
        case MULTI_B_PRESSED, FrontCity_Gym_EventScript_GymTypeExit
        end


FrontCity_Gym_EventScript_SetTypeMixed::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_NONE
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeNormal::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_NORMAL
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeFighting::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_FIGHTING
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeFlying::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_FLYING
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypePoison::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_POISON
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeGround::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_GROUND
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeRock::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_ROCK
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeBug::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_BUG
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeGhost::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_GHOST
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeSteel::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_STEEL
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeFire::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_FIRE
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeWater::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_WATER
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeGrass::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_GRASS
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeElectric::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_ELECTRIC
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypePsychic::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_PSYCHIC
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeIce::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_ICE
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeDragon::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_DRAGON
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeDark::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_DARK
        goto FrontCity_Gym_EventScript_GymTypeSelected

FrontCity_Gym_EventScript_SetTypeFairy::
        setvar VAR_FRONT_CITY_GYM_TYPE, TYPE_FAIRY
        goto FrontCity_Gym_EventScript_GymTypeSelected


FrontCity_Gym_EventScript_GymTypeSelected::
        release
        end

FrontCity_Gym_EventScript_GymTypeExit::
        release
        end


FrontCity_Gym_EventScript_ChooseChallenge::
        lock
        multichoice 13, 4, MULTI_FRONT_CITY_GYM, FALSE
        switch VAR_RESULT
        case 0, FrontCity_Gym_EventScript_SingleBattle
        case 1, FrontCity_Gym_EventScript_DoubleBattle
        case 2, FrontCity_Gym_EventScript_FullBattle
        case 3, FrontCity_Gym_EventScript_CancelChallenge
        case MULTI_B_PRESSED, FrontCity_Gym_EventScript_CancelChallenge
        end

FrontCity_Gym_EventScript_SingleBattle::
        setvar VAR_FRONTIER_FACILITY, FACILITY_FRONT_CITY_GYM
        special SavePlayerParty
        setvar VAR_0x8005, FRONTIER_PARTY_SIZE
        special ChoosePartyForBattleFrontier
        goto_if_eq VAR_RESULT, FALSE, FrontCity_Gym_EventScript_CancelPartySelection
        special ReducePlayerPartyToSelectedMons
        setvar VAR_TEMP_0, 1
        applymovement LOCALID_PLAYER, FrontCity_Gym_Movement_PlayerApproachChallenger
        waitmovement 0
        release
        end

FrontCity_Gym_EventScript_DoubleBattle::
        setvar VAR_FRONTIER_FACILITY, FACILITY_FRONT_CITY_GYM
        special SavePlayerParty
        setvar VAR_0x8005, FRONTIER_DOUBLES_PARTY_SIZE
        special ChoosePartyForBattleFrontier
        goto_if_eq VAR_RESULT, FALSE, FrontCity_Gym_EventScript_CancelPartySelection
        special ReducePlayerPartyToSelectedMons
        setvar VAR_TEMP_0, 2
        applymovement LOCALID_PLAYER, FrontCity_Gym_Movement_PlayerApproachChallenger
        waitmovement 0
        release
        end

FrontCity_Gym_EventScript_FullBattle::
        special SavePlayerParty
        setvar VAR_TEMP_0, 3
        applymovement LOCALID_PLAYER, FrontCity_Gym_Movement_PlayerApproachChallenger
        waitmovement 0
        release
        end

FrontCity_Gym_EventScript_CancelPartySelection::
        special LoadPlayerParty
        setvar VAR_TEMP_0, 0
        applymovement LOCALID_PLAYER, FrontCity_Gym_Movement_PlayerCancelChallenge
        waitmovement 0
        release
        end

FrontCity_Gym_EventScript_CancelChallenge::
        setvar VAR_TEMP_0, 0
        applymovement LOCALID_PLAYER, FrontCity_Gym_Movement_PlayerCancelChallenge
        waitmovement 0
        release
        end


FrontCity_Gym_EventScript_Challenger::
        lock
        faceplayer

        @ Future Front City Gym rules hook goes here.

        special FrontCityGym_PrepareBattle
        dotrainerbattle
        special LoadPlayerParty
        setflag FLAG_TEMP_5
        removeobject LOCALID_TRAINER_GYM
        release
        end



FrontCity_Gym_Movement_PlayerCancelChallenge:
        walk_down
        face_up
        step_end

FrontCity_Gym_Movement_PlayerApproachChallenger:
        walk_up
        walk_up
        walk_up
        walk_up
        walk_up
        walk_up
        walk_up
        walk_up
        walk_up
        walk_up
        face_up
        step_end

FrontCity_Gym_EventScript_HenchmanA::
        lock
        faceplayer
        msgbox FrontCity_Gym_Text_HenchmanA, MSGBOX_DEFAULT
        release
        end

FrontCity_Gym_EventScript_HenchmanB::
        lock
        faceplayer
        msgbox FrontCity_Gym_Text_HenchmanB, MSGBOX_DEFAULT
        release
        end

FrontCity_Gym_Text_HenchmanA::
        .string "The TRAINERS in this region\n"
        .string "are really strong.$"

FrontCity_Gym_Text_HenchmanB::
        .string "Hey, BOSS! I tried to\n"
        .string "stop him.\p"
        .string "I'm sorry...$"
