SproutTower_2F_MapScripts::
	.byte 0

SproutTower_2F_EventScript_SageEdmond::
	trainerbattle_single TRAINER_SPROUT_TOWER_EDMOND, SproutTower_Text_SageEdmondSeen, SproutTower_Text_SageEdmondBeaten
	msgbox SproutTower_Text_SageEdmondAfter, MSGBOX_AUTOCLOSE
	end

SproutTower_Text_SageEdmondSeen:
	.string "Move with the wind, just like\na BELLSPROUT!$"

SproutTower_Text_SageEdmondBeaten:
	.string "I need more practice.$"

SproutTower_Text_SageEdmondAfter:
	.string "I still have much to learn from\nthe way BELLSPROUT moves.$"

SproutTower_2F_EventScript_SageNico::
	trainerbattle_single TRAINER_SPROUT_TOWER_NICO, SproutTower_Text_SageNicoSeen, SproutTower_Text_SageNicoBeaten
	msgbox SproutTower_Text_SageNicoAfter, MSGBOX_AUTOCLOSE
	end

SproutTower_Text_SageNicoSeen:
	.string "Battle as hard as you like.\nThis tower can take it.$"

SproutTower_Text_SageNicoBeaten:
	.string "The tower stood firmer than I did!$"

SproutTower_Text_SageNicoAfter:
	.string "The pillar bends to protect the\ntower, even in an earthquake.$"

SproutTower_2F_EventScript_Xdefend::
	finditem ITEM_X_DEFEND
	end
