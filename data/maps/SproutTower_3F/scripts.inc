SproutTower_3F_MapScripts::
	.byte 0

SproutTower_3F_EventScript_SageNeal::
	trainerbattle_single TRAINER_SPROUT_TOWER_NEAL, SproutTower_Text_SageNealSeen, SproutTower_Text_SageNealBeaten
	msgbox SproutTower_Text_SageNealAfter, MSGBOX_AUTOCLOSE
	end

SproutTower_Text_SageNealSeen:
	.string "The elder knows a move that can\nlight up the darkest cave.$"

SproutTower_Text_SageNealBeaten:
	.string "A bright display of skill!$"

SproutTower_Text_SageNealAfter:
	.string "May your path ahead be bright.$"

SproutTower_3F_EventScript_SageJin::
	trainerbattle_single TRAINER_SPROUT_TOWER_JIN, SproutTower_Text_SageJinSeen, SproutTower_Text_SageJinBeaten
	msgbox SproutTower_Text_SageJinAfter, MSGBOX_AUTOCLOSE
	end

SproutTower_Text_SageJinSeen:
	.string "I train with POKéMON to deepen my\nunderstanding. Will you battle me?$"

SproutTower_Text_SageJinBeaten:
	.string "I have more to learn.$"

SproutTower_Text_SageJinAfter:
	.string "When POKéMON grow stronger,\ntheir trainers grow with them.$"

SproutTower_3F_EventScript_SageTroy::
	trainerbattle_single TRAINER_SPROUT_TOWER_TROY, SproutTower_Text_SageTroySeen, SproutTower_Text_SageTroyBeaten
	msgbox SproutTower_Text_SageTroyAfter, MSGBOX_AUTOCLOSE
	end

SproutTower_Text_SageTroySeen:
	.string "Show me how much you trust\nyour POKéMON.$"

SproutTower_Text_SageTroyBeaten:
	.string "Your trust is clear.$"

SproutTower_Text_SageTroyAfter:
	.string "The elder is just ahead.$"

SproutTower_3F_EventScript_SageLi::
	trainerbattle_single TRAINER_SPROUT_TOWER_LI, SproutTower_Text_SageLiSeen, SproutTower_Text_SageLiBeaten
	lock
	faceplayer
	goto_if_set FLAG_SPROUT_TOWER_FLASH_CLAIMED, SproutTower_3F_EventScript_LiAfter
	checkitem ITEM_HM_FLASH, 1
	goto_if_eq VAR_RESULT, TRUE, SproutTower_3F_EventScript_LiAfter
	msgbox SproutTower_Text_LiFlash, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_SPROUT_TOWER_FLASH_CLAIMED

SproutTower_3F_EventScript_LiAfter:
	msgbox SproutTower_Text_SageLiAfter, MSGBOX_DEFAULT
	release
	end

SproutTower_Text_LiFlash:
	.string "Take this HM. FLASH can light up\n"
	.string "even the darkest caves.$"

SproutTower_Text_SageLiSeen:
	.string "Welcome to the top of the tower.\pLet me see how you and your\nPOKéMON work together.$"

SproutTower_Text_SageLiBeaten:
	.string "You have trained well.$"

SproutTower_Text_SageLiAfter:
	.string "I hope you and your POKéMON\nkeep learning together.$"

SproutTower_3F_EventScript_EscapeRope::
	finditem ITEM_ESCAPE_ROPE
	end

SproutTower_3F_EventScript_Potion::
	finditem ITEM_POTION
	end
