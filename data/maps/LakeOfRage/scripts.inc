LakeOfRage_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LakeOfRage_UpdateTide
	map_script MAP_SCRIPT_ON_LOAD, LakeOfRage_OnLoad
	.byte 0

LakeOfRage_UpdateTide:
	setflag FLAG_VISITED_JOHTO_LAKE_OF_RAGE
	gettime
	goto_if_lt VAR_0x8000, 3, LakeOfRage_EndTideUpdate
	goto_if_lt VAR_0x8000, 9, LakeOfRage_SetLowTide
	goto_if_lt VAR_0x8000, 15, LakeOfRage_EndTideUpdate
	goto_if_lt VAR_0x8000, 21, LakeOfRage_SetLowTide
LakeOfRage_EndTideUpdate:
	end

LakeOfRage_SetLowTide:
	setmaplayoutindex LAYOUT_LAKE_OF_RAGE_LOW_TIDE
	setweather WEATHER_NONE
	end

LakeOfRage_OnLoad::
	special UpdateLakeOfRageObjects
	end

LakeOfRage_EventScript_Dondozo::
	lock
	faceplayer
	playmoncry SPECIES_DONDOZO, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_DONDOZO, 30
	special SetScriptedWildMonShiny
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, LakeOfRage_RemoveDondozo
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, LakeOfRage_RemoveDondozo
	release
	end

LakeOfRage_RemoveDondozo:
	setflag FLAG_HIDE_LAKE_OF_RAGE_DONDOZO
	removeobject VAR_LAST_TALKED
	release
	end

LakeOfRage_EventScript_Andre::
	trainerbattle_single TRAINER_LAKE_OF_RAGE_ANDRE, LakeOfRage_Text_FisherAndreSeen, LakeOfRage_Text_FisherAndreBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LakeOfRage_EventScript_AndreRematch
	msgbox LakeOfRage_Text_FisherAndreAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_EventScript_AndreRematch::
	trainerbattle_rematch TRAINER_LAKE_OF_RAGE_ANDRE, LakeOfRage_Text_FisherAndreSeen, LakeOfRage_Text_FisherAndreBeaten
	msgbox LakeOfRage_Text_FisherAndreAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_Text_FisherAndreSeen:
    .string "Let me battle with the POKéMON I\n"
    .string "just caught!$"

LakeOfRage_Text_FisherAndreBeaten:
    .string "I might be an expert angler, but\n"
    .string "I stink as a POKéMON trainer…$"

LakeOfRage_Text_FisherAndreAfter:
    .string "I won't lose as an angler! I catch\n"
    .string "POKéMON all day.$"

LakeOfRage_EventScript_Lois::
	trainerbattle_single TRAINER_LAKE_OF_RAGE_LOIS, LakeOfRage_Text_CooltrainerfLoisSeen, LakeOfRage_Text_CooltrainerfLoisBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LakeOfRage_EventScript_LoisRematch
	msgbox LakeOfRage_Text_CooltrainerfLoisAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_EventScript_LoisRematch::
	trainerbattle_rematch TRAINER_LAKE_OF_RAGE_LOIS, LakeOfRage_Text_CooltrainerfLoisSeen, LakeOfRage_Text_CooltrainerfLoisBeaten
	msgbox LakeOfRage_Text_CooltrainerfLoisAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_Text_CooltrainerfLoisSeen:
    .string "I came here hoping to see a shiny\n"
    .string "DONDOZO. While I wait, let's battle!$"

LakeOfRage_Text_CooltrainerfLoisBeaten:
    .string "Good going!$"

LakeOfRage_Text_CooltrainerfLoisAfter:
    .string "Come to think of it, I've seen a\n"
    .string "pink BUTTERFREE.$"

LakeOfRage_EventScript_Aaron::
	trainerbattle_single TRAINER_LAKE_OF_RAGE_AARON, LakeOfRage_Text_CooltrainermAaronSeen, LakeOfRage_Text_CooltrainermAaronBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, LakeOfRage_EventScript_AaronRematch
	msgbox LakeOfRage_Text_CooltrainermAaronAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_EventScript_AaronRematch::
	trainerbattle_rematch TRAINER_LAKE_OF_RAGE_AARON, LakeOfRage_Text_CooltrainermAaronSeen, LakeOfRage_Text_CooltrainermAaronBeaten
	msgbox LakeOfRage_Text_CooltrainermAaronAfter, MSGBOX_AUTOCLOSE
	end

LakeOfRage_Text_CooltrainermAaronSeen:
    .string "If a trainer spots another trainer,\n"
    .string "he has to make a challenge.\p"
    .string "That is our destiny.$"

LakeOfRage_Text_CooltrainermAaronBeaten:
    .string "Whew… Good battle.$"

LakeOfRage_Text_CooltrainermAaronAfter:
    .string "POKéMON and their trainer become\n"
    .string "powerful through constant battling.$"

LakeOfRage_EventScript_ItemFullRestore::
	finditem ITEM_FULL_RESTORE
	end

LakeOfRage_EventScript_ItemMaxRevive::
	finditem ITEM_MAX_REVIVE
	end

LakeOfRage_EventScript_ItemRareCandy::
	finditem ITEM_RARE_CANDY
	end
