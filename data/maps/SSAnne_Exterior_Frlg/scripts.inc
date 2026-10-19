SSAnne_Exterior_Frlg_MapScripts::
    map_script MAP_SCRIPT_ON_LOAD, SSAnne_Exterior_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SSAnne_Exterior_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SSAnne_Exterior_OnFrame
	.byte 0

SSAnne_Exterior_OnLoad::
    goto_if_unset FLAG_SYS_DEXNAV_GET, SSAnne_Exterior_OnLoad_CheckMewTruck
    clearflag FLAG_HIDE_SS_ANNE

SSAnne_Exterior_OnLoad_CheckMewTruck::
    goto_if_set FLAG_MOVED_MEW_TRUCK, SSAnne_Exterior_OnLoadDone
    setflag FLAG_DEFEATED_MEW_TRUCK

SSAnne_Exterior_OnLoadDone::
    end

SSAnne_Exterior_OnTransition::
	setworldmapflag FLAG_WORLD_MAP_SSANNE_EXTERIOR
    goto_if_set FLAG_MOVED_MEW_TRUCK, SSAnne_Exterior_EventScript_LoadMovedTruck
    removeobject LOCALID_SS_ANNE_MEW
    end

SSAnne_Exterior_EventScript_LoadMovedTruck::
    setmetatile 55, 1, 515, TRUE
    setmetatile 56, 1, 515, TRUE
    setmetatile 55, 2, 795, TRUE
    setmetatile 56, 2, 795, TRUE
    setmetatile 57, 2, 795, TRUE
    setmetatile 55, 3, 449, TRUE
    setmetatile 56, 3, 449, TRUE
    setmetatile 57, 3, 449, TRUE
    setobjectxy LOCALID_SS_ANNE_MEW, 56, 3
    end

SSAnne_Exterior_OnFrame::
	map_script_2 VAR_MAP_SCENE_VERMILION_CITY, 1, SSAnne_Exterior_ExitSSAnne
	.2byte 0

SSAnne_Exterior_ExitSSAnne::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_le VAR_0x8005, 6, SSAnne_Exterior_WalkDown
	call_if_ge VAR_0x8005, 7, SSAnne_Exterior_WalkInPlaceDown
	fadenewbgm MUS_RG_SURF
	delay 50
	special DoSSAnneDepartureCutscene
	waitstate
	removeobject LOCALID_SS_ANNE
	applymovement LOCALID_PLAYER, SSAnne_Exterior_Movement_Exit
	waitmovement 0
	setvar VAR_MAP_SCENE_VERMILION_CITY, 2
	setvar VAR_VERMILION_CITY_TICKET_CHECK_TRIGGER, 0
	warp MAP_VERMILION_CITY, 23, 34
	waitstate
	releaseall
	end

SSAnne_Exterior_WalkDown::
	applymovement LOCALID_PLAYER, SSAnne_Exterior_Movement_WalkDown
	waitmovement 0
	return

SSAnne_Exterior_WalkInPlaceDown::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

SSAnne_Exterior_Movement_Exit::
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SSAnne_Exterior_Movement_WalkDown::
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

SSAnne_Exterior_EventScript_MewTruck::
    lockall
    goto_if_set FLAG_MOVED_MEW_TRUCK, SSAnne_Exterior_EventScript_TruckAlreadyMoved
    goto_if_set FLAG_SYS_USE_STRENGTH, SSAnne_Exterior_EventScript_MoveMewTruck
    checkfieldmove FIELD_MOVE_STRENGTH, TRUE
    goto_if_eq VAR_RESULT, PARTY_SIZE, SSAnne_Exterior_EventScript_CantMoveMewTruck
    setfieldeffectargument 0, VAR_RESULT
    msgbox SSAnne_Exterior_Text_UseStrengthOnTruck, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, SSAnne_Exterior_EventScript_CancelMewTruck
    closemessage
    dofieldeffect FLDEFF_USE_STRENGTH
    waitstate
    setflag FLAG_SYS_USE_STRENGTH
    msgbox Text_MonUsedStrength, MSGBOX_DEFAULT
    goto SSAnne_Exterior_EventScript_MoveMewTruck
    end

SSAnne_Exterior_EventScript_MoveMewTruck::
    setmetatile 55, 1, 515, TRUE
    setmetatile 56, 1, 515, TRUE
    setmetatile 55, 2, 795, TRUE
    setmetatile 56, 2, 795, TRUE
    setmetatile 57, 2, 795, TRUE
    setmetatile 55, 3, 449, TRUE
    setmetatile 56, 3, 449, TRUE
    setmetatile 57, 3, 449, TRUE
    special DrawWholeMapView

    setobjectxy LOCALID_MEW_TRUCK, 56, 2
    delay 10
    setobjectxy LOCALID_MEW_TRUCK, 56, 1
    delay 10
    setobjectxy LOCALID_MEW_TRUCK, 56, 0
    delay 10
    removeobject LOCALID_MEW_TRUCK

    setflag FLAG_MOVED_MEW_TRUCK
    clearflag FLAG_DEFEATED_MEW_TRUCK

    addobject LOCALID_SS_ANNE_MEW
    delay 10
    setobjectxy LOCALID_SS_ANNE_MEW, 56, 1
    delay 10
    setobjectxy LOCALID_SS_ANNE_MEW, 56, 2
    delay 10
    setobjectxy LOCALID_SS_ANNE_MEW, 56, 3
    delay 10

    msgbox SSAnne_Exterior_Text_MewRevealed, MSGBOX_DEFAULT
    releaseall
    end

SSAnne_Exterior_EventScript_TruckAlreadyMoved::
    msgbox SSAnne_Exterior_Text_TruckAlreadyMoved, MSGBOX_DEFAULT
    releaseall
    end

SSAnne_Exterior_EventScript_CantMoveMewTruck::
    msgbox SSAnne_Exterior_Text_TruckTooHeavy, MSGBOX_DEFAULT
    releaseall
    end

SSAnne_Exterior_EventScript_CancelMewTruck::
    closemessage
    releaseall
    end

SSAnne_Exterior_EventScript_Mew::
    lock
    faceplayer
    waitse
    playmoncry SPECIES_MEW, CRY_MODE_ENCOUNTER
    message SSAnne_Exterior_Text_Mew
    waitmessage
    waitmoncry
    delay 20
    playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
    waitbuttonpress
    setwildbattle SPECIES_MEW, 30
    setflag FLAG_SYS_CTRL_OBJ_DELETE
    special BattleSetup_StartLegendaryBattle
    clearflag FLAG_SYS_CTRL_OBJ_DELETE
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_eq VAR_RESULT, B_OUTCOME_WON, SSAnne_Exterior_EventScript_DefeatedMew
    goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, SSAnne_Exterior_EventScript_DefeatedMew
    goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SSAnne_Exterior_EventScript_RanFromMew
    goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SSAnne_Exterior_EventScript_RanFromMew
    setflag FLAG_DEFEATED_MEW_TRUCK
    release
    end

SSAnne_Exterior_EventScript_DefeatedMew::
    setflag FLAG_DEFEATED_MEW_TRUCK
    goto EventScript_RemoveStaticMon
    end

SSAnne_Exterior_EventScript_RanFromMew::
    setvar VAR_0x8004, SPECIES_MEW
    goto EventScript_MonFlewAway
    end

SSAnne_Exterior_Text_UseStrengthOnTruck::
    .string "The truck is extremely heavy.\p"
    .string "Would you like to use STRENGTH?$"

SSAnne_Exterior_Text_TruckTooHeavy::
    .string "The truck is far too heavy to move.$"

SSAnne_Exterior_Text_TruckAlreadyMoved::
    .string "The truck has already been moved.$"

SSAnne_Exterior_Text_MewRevealed::
    .string "Something was hiding underneath!$"

SSAnne_Exterior_Text_Mew::
    .string "Mew!$"
