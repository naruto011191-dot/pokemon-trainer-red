@ Johto V4: BurnedTower_1F, geografia; nessuna storia o NPC
BurnedTower_1F_MapScripts::
    .byte 0

BurnedTower_1F_EventScript_Item_HP_UP::
	finditem ITEM_HP_UP
	end

BurnedTower_1F_EventScript_Item_ETHER::
	finditem ITEM_ETHER
	end

BurnedTower_1F_EventScript_Nard::
	trainerbattle_single TRAINER_BURNED_TOWER_NARD, BurnedTower_1F_Text_NardSeen, BurnedTower_1F_Text_NardBeaten
	msgbox BurnedTower_1F_Text_NardAfter, MSGBOX_AUTOCLOSE
	end

BurnedTower_1F_EventScript_Richardo::
	trainerbattle_single TRAINER_BURNED_TOWER_RICHARDO, BurnedTower_1F_Text_RichardoSeen, BurnedTower_1F_Text_RichardoBeaten
	msgbox BurnedTower_1F_Text_RichardoAfter, MSGBOX_AUTOCLOSE
	end

BurnedTower_1F_Text_NardSeen:
	.string "It takes practice to breathe fire.\p"
	.string "A battle takes practice, too.\n"
	.string "How about one?$"

BurnedTower_1F_Text_NardBeaten:
	.string "You're on fire today!$"

BurnedTower_1F_Text_NardAfter:
	.string "Lightning started the fire that\n"
	.string "burned down this tower.\p"
	.string "Just look at what it left behind.$"

BurnedTower_1F_Text_RichardoSeen:
	.string "I thought I might find something\n"
	.string "valuable among these ruins.\p"
	.string "A battle will do for now!$"

BurnedTower_1F_Text_RichardoBeaten:
	.string "I didn't see that coming!$"

BurnedTower_1F_Text_RichardoAfter:
	.string "I think I'll leave these ruins\n"
	.string "the way I found them.$"
