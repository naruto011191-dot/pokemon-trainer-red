SproutTower_1F_MapScripts::
	.byte 0

SproutTower_1F_EventScript_Teacher::
	msgbox SproutTower_1F_Text_Teacher, MSGBOX_NPC
	end

SproutTower_1F_Text_Teacher:
	.string "Can you feel the pillar sway?\nSomeone must be training upstairs.$"

SproutTower_1F_EventScript_Sage2::
	msgbox SproutTower_1F_Text_Sage2, MSGBOX_NPC
	end

SproutTower_1F_Text_Sage2:
	.string "This tower was built long ago\nas a place for POKéMON to train.$"

SproutTower_1F_EventScript_Sage1::
	msgbox SproutTower_1F_Text_Sage1, MSGBOX_NPC
	end

SproutTower_1F_Text_Sage1:
	.string "The elder waits at the top.\nProve yourself and he may teach\lyou about FLASH.$"

SproutTower_1F_EventScript_Granny::
	msgbox SproutTower_1F_Text_Granny, MSGBOX_NPC
	end

SproutTower_1F_Text_Granny:
	.string "Legend says a towering BELLSPROUT\nbecame the pillar in this room.$"

SproutTower_1F_EventScript_SageChow::
	trainerbattle_single TRAINER_SPROUT_TOWER_CHOW, SproutTower_Text_SageChowSeen, SproutTower_Text_SageChowBeaten
	msgbox SproutTower_Text_SageChowAfter, MSGBOX_AUTOCLOSE
	end

SproutTower_Text_SageChowSeen:
	.string "We watch over this tower.\nLet us honor POKéMON with a battle.$"

SproutTower_Text_SageChowBeaten:
	.string "I thank you for the battle.$"

SproutTower_Text_SageChowAfter:
	.string "People and POKéMON rely on each\nother. Never forget that.$"

SproutTower_1F_EventScript_ItemParalyzeHeal::
	finditem ITEM_PARALYZE_HEAL
	end
