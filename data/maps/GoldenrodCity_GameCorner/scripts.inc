@ Johto V4: GoldenrodCity_GameCorner, geografia; nessuna storia o NPC
GoldenrodCity_GameCorner_MapScripts::
    .byte 0

GoldenrodCity_GameCorner_EventScript_SlotMachine::
	lockall
	goto_if_unset FLAG_GOT_COIN_CASE, CeladonCity_GameCorner_EventScript_SlotMachineNoCoinCase
	msgbox CeladonCity_GameCorner_Text_SlotMachineWantToPlay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CeladonCity_GameCorner_EventScript_DontPlaySlotMachine
	setfieldeffectargument 0, LOCALID_PLAYER
	setfieldeffectargument 1, MAP_NUM(MAP_GOLDENROD_CITY_GAME_CORNER)
	setfieldeffectargument 2, MAP_GROUP(MAP_GOLDENROD_CITY_GAME_CORNER)
	dofieldeffect FLDEFF_SMILEY_FACE_ICON
	waitfieldeffect FLDEFF_SMILEY_FACE_ICON
	specialvar VAR_RESULT, GetRandomSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end
