@ Johto V4: GoldenrodCity_DepartmentStoreElevator, geografia; nessuna storia o NPC
GoldenrodCity_DepartmentStoreElevator_MapScripts::
    .byte 0

GoldenrodDeptElevator_EventScript_Panel::
	lockall
	special GetElevatorFloor
	copyvar VAR_0x8005, VAR_ELEVATOR_FLOOR
	multichoice 20, 0, MULTI_GOLDENROD_DEPT_ELEVATOR, FALSE
	goto_if_gt VAR_RESULT, 6, GoldenrodDeptElevator_EventScript_Exit
	setvar VAR_0x8006, 6
	subvar VAR_0x8006, VAR_RESULT
	goto_if_eq VAR_0x8005, VAR_0x8006, GoldenrodDeptElevator_EventScript_Exit
	switch VAR_RESULT
	case 0, GoldenrodDeptElevator_EventScript_6F
	case 1, GoldenrodDeptElevator_EventScript_5F
	case 2, GoldenrodDeptElevator_EventScript_4F
	case 3, GoldenrodDeptElevator_EventScript_3F
	case 4, GoldenrodDeptElevator_EventScript_2F
	case 5, GoldenrodDeptElevator_EventScript_1F
	case 6, GoldenrodDeptElevator_EventScript_B1F
	releaseall
	end

GoldenrodDeptElevator_EventScript_6F:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPARTMENT_STORE_6F, 2
	goto GoldenrodDeptElevator_EventScript_Move

GoldenrodDeptElevator_EventScript_5F:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPARTMENT_STORE_5F, 2
	goto GoldenrodDeptElevator_EventScript_Move

GoldenrodDeptElevator_EventScript_4F:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPARTMENT_STORE_4F, 2
	goto GoldenrodDeptElevator_EventScript_Move

GoldenrodDeptElevator_EventScript_3F:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPARTMENT_STORE_3F, 2
	goto GoldenrodDeptElevator_EventScript_Move

GoldenrodDeptElevator_EventScript_2F:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPARTMENT_STORE_2F, 2
	goto GoldenrodDeptElevator_EventScript_Move

GoldenrodDeptElevator_EventScript_1F:
	setdynamicwarp MAP_GOLDENROD_CITY_DEPARTMENT_STORE_1F, 2
	goto GoldenrodDeptElevator_EventScript_Move

GoldenrodDeptElevator_EventScript_B1F:
	setdynamicwarp MAP_GOLDENROD_CITY_UNDERGROUND_TUNNEL, 2
	goto GoldenrodDeptElevator_EventScript_Move

GoldenrodDeptElevator_EventScript_Move:
	special AnimateElevator
	waitstate

GoldenrodDeptElevator_EventScript_Exit:
	releaseall
	end
