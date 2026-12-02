Route34_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route34_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, Route34_OnLoad
	.byte 0

Route34_OnTransition::
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_2
	specialvar VAR_RESULT, GetDaycareState
	call_if_eq VAR_RESULT, DAYCARE_EGG_WAITING, Route34_PositionDaycareMan
	getdaycaregfx VAR_OBJ_GFX_ID_E, VAR_OBJ_GFX_ID_F, VAR_TEMP_0, VAR_TEMP_1
	goto_if_eq VAR_RESULT, 2, Route34_ShowTwoDaycareMons
	goto_if_eq VAR_RESULT, 1, Route34_ShowOneDaycareMon
	end

Route34_OnLoad:
	clearflag FLAG_TEMP_1E
	end

Route34_PositionDaycareMan::
	setobjectxyperm LOCALID_ROUTE34_DAYCARE_MAN, 30, 34
	return

Route34_ShowTwoDaycareMons::
	clearflag FLAG_TEMP_2
Route34_ShowOneDaycareMon::
	clearflag FLAG_TEMP_1
	end

Route34_EventScript_DaycareMan::
	lock
	faceplayer
	special GetDaycareMonNicknames
	specialvar VAR_RESULT, GetDaycareState
	goto_if_eq VAR_RESULT, DAYCARE_EGG_WAITING, Route34_EventScript_DaycareEggWaiting
	goto_if_eq VAR_RESULT, DAYCARE_ONE_MON, Route34_EventScript_CheckOnOneMon
	goto_if_eq VAR_RESULT, DAYCARE_TWO_MONS, Route34_EventScript_CheckOnTwoMons
	msgbox DayCare_Text_ImDaycareManSpeakToMyWife
	release
	end

Route34_EventScript_DaycareEggWaiting::
	msgbox DayCare_Text_DoYouWantEgg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route34_EventScript_DaycareAcceptEgg
	msgbox DayCare_Text_IWillKeepDoYouWantIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route34_EventScript_DaycareAcceptEgg
	msgbox DayCare_Text_IllKeepIt
	special RejectEggFromDayCare
	release
	end

Route34_EventScript_DaycareAcceptEgg::
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_ne VAR_RESULT, PARTY_SIZE, Route34_EventScript_DaycareReceivedEgg
	msgbox DayCare_Text_YouHaveNoRoomForIt
	release
	end

Route34_EventScript_DaycareReceivedEgg::
	textcolor NPC_TEXT_COLOR_NEUTRAL
	message DayCare_Text_ReceivedEgg
	call EventScript_RestorePrevTextColor
	playfanfare MUS_LEVEL_UP
	waitfanfare
	waitbuttonpress
	msgbox DayCare_Text_TakeGoodCareOfIt
	special GiveEggFromDaycare
	release
	end

Route34_EventScript_CheckOnOneMon::
	special GetDaycareMonNicknames
	msgbox DayCare_Text_YourMonIsDoingFine
	release
	end

Route34_EventScript_CheckOnTwoMons::
	special GetDaycareMonNicknames
	msgbox DayCare_Text_YourMonsAreDoingFine
	special SetDaycareCompatibilityString
	special ShowFieldMessageStringVar4
	waitmessage
	waitbuttonpress
	release
	end

Route34_EventScript_YoungsterSamuel::
	trainerbattle_single TRAINER_ROUTE34_SAMUEL, Route34_Text_YoungsterSamuelSeen, Route34_Text_YoungsterSamuelBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_YoungsterSamuelRematch
	msgbox Route34_Text_YoungsterSamuelAfter, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_YoungsterSamuelRematch::
	trainerbattle_rematch TRAINER_ROUTE34_SAMUEL, Route34_Text_YoungsterSamuelSeen, Route34_Text_YoungsterSamuelBeaten
	msgbox Route34_Text_YoungsterSamuelAfter, MSGBOX_AUTOCLOSE
	end

Route34_Text_YoungsterSamuelSeen:
	.string "Got a minute? I want to practice!$"

Route34_Text_YoungsterSamuelBeaten:
	.string "That was a close one!$"

Route34_Text_YoungsterSamuelAfter:
	.string "I want to run my own GYM someday.$"

Route34_EventScript_PokefanMBrandon::
	trainerbattle_single TRAINER_ROUTE34_BRANDON, Route34_Text_PokefanMBrandonSeen, Route34_Text_PokefanMBrandonBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_PokefanMBrandonRematch
	msgbox Route34_Text_PokefanMBrandonAfter, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_PokefanMBrandonRematch::
	trainerbattle_rematch TRAINER_ROUTE34_BRANDON, Route34_Text_PokefanMBrandonSeen, Route34_Text_PokefanMBrandonBeaten
	msgbox Route34_Text_PokefanMBrandonAfter, MSGBOX_AUTOCLOSE
	end

Route34_Text_PokefanMBrandonSeen:
	.string "I just picked up my SNUBBULL\nfrom DAY-CARE. Ready to battle?$"

Route34_Text_PokefanMBrandonBeaten:
	.string "We still have more to learn.$"

Route34_Text_PokefanMBrandonAfter:
	.string "It learned new moves at DAY-CARE!$"

Route34_EventScript_CamperTodd::
	trainerbattle_single TRAINER_ROUTE34_TODD, Route34_Text_CamperToddSeen, Route34_Text_CamperToddBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_CamperToddRematch
	msgbox Route34_Text_CamperToddAfter, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_CamperToddRematch::
	trainerbattle_rematch TRAINER_ROUTE34_TODD, Route34_Text_CamperToddSeen, Route34_Text_CamperToddBeaten
	msgbox Route34_Text_CamperToddAfter, MSGBOX_AUTOCLOSE
	end

Route34_Text_CamperToddSeen:
	.string "I raised this AZUMARILL myself.\nWant to see what it can do?$"

Route34_Text_CamperToddBeaten:
	.string "Looks like I have work to do.$"

Route34_Text_CamperToddAfter:
	.string "Maybe the DAY-CARE can help.$"

Route34_EventScript_YoungsterIan::
	trainerbattle_single TRAINER_ROUTE34_IAN, Route34_Text_YoungsterIanSeen, Route34_Text_YoungsterIanBeaten
	msgbox Route34_Text_YoungsterIanAfter, MSGBOX_AUTOCLOSE
	end

Route34_Text_YoungsterIanSeen:
	.string "Nobody in my class can beat me!$"

Route34_Text_YoungsterIanBeaten:
	.string "Guess I still have a lot to learn.$"

Route34_Text_YoungsterIanAfter:
	.string "Wait until I tell my classmates!$"

Route34_EventScript_Jenn::
	trainerbattle_single TRAINER_ROUTE34_JENN, Route34_Text_JennSeen, Route34_Text_JennBeaten
	msgbox Route34_Text_JennAfter, MSGBOX_AUTOCLOSE
	end

Route34_Text_JennSeen:
	.string "Hey! How did you find our beach?$"

Route34_Text_JennBeaten:
	.string "IRENE, a little help here?$"

Route34_Text_JennAfter:
	.string "A day at the beach does me good.$"

Route34_EventScript_Irene::
	trainerbattle_single TRAINER_ROUTE34_IRENE, Route34_Text_IreneSeen, Route34_Text_IreneBeaten
	msgbox Route34_Text_IreneAfter, MSGBOX_AUTOCLOSE
	end

Route34_Text_IreneSeen:
	.string "You battled JENN? My turn, then!$"

Route34_Text_IreneBeaten:
	.string "You got past me, too!$"

Route34_Text_IreneAfter:
	.string "We come here to get some quiet.$"

Route34_EventScript_Kate::
	trainerbattle_single TRAINER_ROUTE34_KATE, Route34_Text_KateSeen, Route34_Text_KateBeaten
	msgbox Route34_Text_KateAfter, MSGBOX_AUTOCLOSE
	end

Route34_Text_KateSeen:
	.string "My sisters told me about you.\nLet me see how you battle!$"

Route34_Text_KateBeaten:
	.string "You earned that win.$"

Route34_Text_KateAfter:
	.string "Sorry we startled you. Few people\nfind their way down here.$"

Route34_EventScript_OfficerKeith::
	trainerbattle_single TRAINER_ROUTE34_KEITH, Route34_Text_OfficerKeithSeen, Route34_Text_OfficerKeithBeaten
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_OfficerKeithRematch
	msgbox Route34_Text_OfficerKeithAfter, MSGBOX_AUTOCLOSE
	end

Route34_EventScript_OfficerKeithRematch::
	trainerbattle_rematch TRAINER_ROUTE34_KEITH, Route34_Text_OfficerKeithSeen, Route34_Text_OfficerKeithBeaten
	msgbox Route34_Text_OfficerKeithAfter, MSGBOX_AUTOCLOSE
	end

Route34_Text_OfficerKeithSeen:
	.string "Stay alert out here.\nShow me how you handle a battle!$"

Route34_Text_OfficerKeithBeaten:
	.string "You can look after yourself.$"

Route34_Text_OfficerKeithAfter:
	.string "All clear. Safe travels!$"

Route34_EventScript_PicnickerGina::
	trainerbattle_single TRAINER_ROUTE34_GINA, Route34_Text_PicnickerGinaSeen, Route34_Text_PicnickerGinaBeaten
	msgbox Route34_Text_PicnickerGinaAfter, MSGBOX_AUTOCLOSE
	end

Route34_Text_PicnickerGinaSeen:
	.string "How about a practice battle?$"

Route34_Text_PicnickerGinaBeaten:
	.string "You gave me plenty to work on.$"

Route34_Text_PicnickerGinaAfter:
	.string "Next time I hope I can keep up!$"

Route34_EventScript_Item_SoftSand::
	finditem ITEM_SOFT_SAND
	end

Route34_EventScript_Item_RareCandy::
	finditem ITEM_RARE_CANDY
	end

Route34_EventScript_Item_SuperPotion::
	finditem ITEM_SUPER_POTION
	end

Route34_EventScript_Surfer::
	lock
	faceplayer
	goto_if_set FLAG_GOLDENROD_SURFBOARD_PIKACHU_CAUGHT, Route34_EventScript_SurferAfterBattle
	setflag FLAG_GOLDENROD_SURFBOARD_PIKACHU_UNLOCKED
	msgbox Route34_Text_Surfer, MSGBOX_DEFAULT
	release
	end

Route34_EventScript_SurferAfterBattle:
	checkitem ITEM_WAILMER_PAIL
	goto_if_eq VAR_RESULT, TRUE, Route34_EventScript_SurferThanks
	msgbox Route34_Text_SurferReward, MSGBOX_DEFAULT
	giveitem ITEM_WAILMER_PAIL
	release
	end

Route34_EventScript_SurferThanks:
	msgbox Route34_Text_SurferThanks, MSGBOX_DEFAULT
	release
	end

Route34_EventScript_SurfboardPikachu::
	lock
	faceplayer
	goto_if_unset FLAG_GOLDENROD_SURFBOARD_PIKACHU_UNLOCKED, Route34_EventScript_MeetSurfer
	setvar VAR_0x8004, PARTY_SIZE
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_eq VAR_RESULT, 0, Route34_EventScript_HealFirst
	playmoncry SPECIES_PIKACHU, CRY_MODE_NORMAL
	waitmoncry
	msgbox Route34_Text_Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route34_EventScript_TryLater
	closemessage
	setwildbattle SPECIES_PIKACHU_SURFBOARD, 63
	special PrepareSurfboardPikachuEncounter
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	call_if_eq VAR_RESULT, B_OUTCOME_WON, Route34_EventScript_RecordPikachuVictory
	release
	end

Route34_EventScript_RecordPikachuVictory:
	setflag FLAG_GOLDENROD_SURFBOARD_PIKACHU_CAUGHT
	removeobject VAR_LAST_TALKED
	return

Route34_EventScript_MeetSurfer:
	msgbox Route34_Text_MeetSurfer, MSGBOX_DEFAULT
	release
	end

Route34_EventScript_HealFirst:
	msgbox Route34_Text_HealFirst, MSGBOX_DEFAULT
	release
	end

Route34_EventScript_TryLater:
	msgbox Route34_Text_TryLater, MSGBOX_DEFAULT
	release
	end

Route34_Text_Surfer:
	.string "See my PIKACHU on that surfboard?\p"
	.string "It won't come home until someone\n"
	.string "beats it in a battle. Can you help?\p"
	.string "Surf out and talk to it.\n"
	.string "Please don't try to catch it.$"

Route34_Text_SurferReward:
	.string "PIKACHU came home! Thanks!\p"
	.string "Take this to water your BERRIES.$"

Route34_Text_SurferThanks:
	.string "Thanks for bringing PIKACHU home!$"

Route34_Text_Offer:
	.string "PIKACHU is ready to battle!\n"
	.string "Do you want to challenge it?$"

Route34_Text_MeetSurfer:
	.string "PIKACHU balances on its board.\n"
	.string "The surfer waves you over.$"

Route34_Text_HealFirst:
	.string "Come back after you've healed\n"
	.string "your POKéMON.$"

Route34_Text_TryLater:
	.string "PIKACHU will be here when\n"
	.string "you're ready.$"
