FiveIsland_MemorialPillar_Frlg_MapScripts::
        map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_MemorialPillar_OnTransition
        .byte 0

FiveIsland_MemorialPillar_OnTransition::
        setflag FLAG_HIDE_MEMORIAL_PILLAR_RAYQUAZA
        goto_if_unset FLAG_SYS_GAME_CLEAR, FiveIsland_MemorialPillar_OnTransitionEnd
        goto_if_unset FLAG_UNLOCKED_WEATHER_TRIO, FiveIsland_MemorialPillar_OnTransitionEnd
        goto_if_set FLAG_FOUGHT_MEMORIAL_PILLAR_RAYQUAZA, FiveIsland_MemorialPillar_OnTransitionEnd
        clearflag FLAG_HIDE_MEMORIAL_PILLAR_RAYQUAZA
FiveIsland_MemorialPillar_OnTransitionEnd::
        call FiveIsland_MemorialPillar_EventScript_UpdateFezandipiti
        call FiveIsland_MemorialPillar_EventScript_UpdateTapuFini
        end

FiveIsland_MemorialPillar_EventScript_UpdateFezandipiti::
        setflag FLAG_HIDE_MEMORIAL_PILLAR_FEZANDIPITI
        goto_if_unset FLAG_DEFEATED_NECROZMA_DAWN, FiveIsland_MemorialPillar_EventScript_UpdateFezandipitiReturn
        goto_if_set FLAG_DEFEATED_FEZANDIPITI, FiveIsland_MemorialPillar_EventScript_UpdateFezandipitiReturn
        clearflag FLAG_HIDE_MEMORIAL_PILLAR_FEZANDIPITI

FiveIsland_MemorialPillar_EventScript_UpdateFezandipitiReturn::
        return

FiveIsland_MemorialPillar_EventScript_UpdateTapuFini::
        setflag FLAG_HIDE_MEMORIAL_PILLAR_TAPU_FINI
        goto_if_unset FLAG_DEFEATED_RAINBOW_CAVE_DUO, FiveIsland_MemorialPillar_EventScript_UpdateTapuFiniReturn
        goto_if_set FLAG_DEFEATED_TAPU_FINI, FiveIsland_MemorialPillar_EventScript_UpdateTapuFiniReturn
        clearflag FLAG_HIDE_MEMORIAL_PILLAR_TAPU_FINI

FiveIsland_MemorialPillar_EventScript_UpdateTapuFiniReturn::
        return

FiveIsland_MemorialPillar_EventScript_MemorialMan::
	lock
	goto_if_set FLAG_GOT_TM42_AT_MEMORIAL_PILLAR, FiveIsland_MemorialPillar_EventScript_AlreadyGotTM42
	goto_if_set FLAG_NO_ROOM_FOR_TM42_AT_MEMORIAL_PILLAR, FiveIsland_MemorialPillar_EventScript_ReturnedForTM42
	msgbox FiveIsland_MemorialPillar_Text_ScrubScrub
	closemessage
	applymovement LOCALID_MEMORIAL_MAN, Common_Movement_FacePlayer
	waitmovement 0
	delay 45
	msgbox FiveIsland_MemorialPillar_Text_YourMonsLookHealthy
	applymovement LOCALID_MEMORIAL_MAN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox FiveIsland_MemorialPillar_Text_ThisIsWhereIBuriedMyOnix
	release
	end

FiveIsland_MemorialPillar_EventScript_AlreadyGotTM42::
	msgbox FiveIsland_MemorialPillar_Text_ScrubScrubTectonix
	release
	end

FiveIsland_MemorialPillar_EventScript_ReturnedForTM42::
	msgbox FiveIsland_MemorialPillar_Text_StillHaveThingAsMyThanks
	giveitem ITEM_DREAD_PLATE
	goto_if_eq VAR_RESULT, FALSE, FiveIsland_MemorialPillar_EventScript_NoRoomForTM42
	call FiveIsland_MemorialPillar_EventScript_ReceivedTM42
	release
	end

FiveIsland_MemorialPillar_EventScript_Memorial::
	lockall
	goto_if_set FLAG_GOT_TM42_AT_MEMORIAL_PILLAR, FiveIsland_MemorialPillar_EventScript_MemorialLemonadeAlreadyPlaced
	goto_if_set FLAG_NO_ROOM_FOR_TM42_AT_MEMORIAL_PILLAR, FiveIsland_MemorialPillar_EventScript_MemorialLemonadeAlreadyPlaced
	msgbox FiveIsland_MemorialPillar_Text_HereLiesTectonixLemonadeOffering
	checkitem ITEM_LEMONADE
	goto_if_eq VAR_RESULT, TRUE, FiveIsland_MemorialPillar_EventScript_AskPlaceLemonade
	releaseall
	end

FiveIsland_MemorialPillar_EventScript_AskPlaceLemonade::
	msgbox FiveIsland_MemorialPillar_Text_LeaveAnotherLemonadeOffering, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FiveIsland_MemorialPillar_EventScript_PlaceLemonade
	releaseall
	end

FiveIsland_MemorialPillar_EventScript_PlaceLemonade::
	removeitem ITEM_LEMONADE
	msgbox FiveIsland_MemorialPillar_Text_PlacedCanOfLemonade
	closemessage
	applymovement LOCALID_MEMORIAL_MAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 45
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	textcolor NPC_TEXT_COLOR_MALE
	msgbox FiveIsland_MemorialPillar_Text_ThankYouPleaseTakeThis
	giveitem ITEM_DREAD_PLATE
	goto_if_eq VAR_RESULT, FALSE, FiveIsland_MemorialPillar_EventScript_NoRoomForTM42
	call FiveIsland_MemorialPillar_EventScript_ReceivedTM42
	releaseall
	end

FiveIsland_MemorialPillar_EventScript_ReceivedTM42::
	msgbox FiveIsland_MemorialPillar_Text_BeGoodToYourMonsToo
	applymovement LOCALID_MEMORIAL_MAN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	setflag FLAG_GOT_TM42_AT_MEMORIAL_PILLAR
	return

FiveIsland_MemorialPillar_EventScript_NoRoomForTM42::
	setflag FLAG_NO_ROOM_FOR_TM42_AT_MEMORIAL_PILLAR
	msgbox FiveIsland_MemorialPillar_Text_DontHaveRoomForIt
	releaseall
	end

FiveIsland_MemorialPillar_EventScript_MemorialLemonadeAlreadyPlaced::
	msgbox FiveIsland_MemorialPillar_Text_HereLiesTectonix
	releaseall
	end

FiveIsland_MemorialPillar_Text_MiloIntro::
	.string "I'm the eldest of the BIRD\n"
	.string "BROTHERS.\p"
	.string "The best thing about birds…\n"
	.string "It has to be the beak.$"

FiveIsland_MemorialPillar_Text_MiloDefeat::
	.string "Oh, so sharp!$"

FiveIsland_MemorialPillar_Text_MiloPostBattle::
	.string "You can fly to FOUR ISLAND from\n"
	.string "here.$"

FiveIsland_MemorialPillar_Text_ChazIntro::
	.string "I'm the middle kid of the BIRD\n"
	.string "BROTHERS.\p"
	.string "The best thing about birds…\n"
	.string "It has to be the wings.$"

FiveIsland_MemorialPillar_Text_ChazDefeat::
	.string "Flap, flap!$"

FiveIsland_MemorialPillar_Text_ChazPostBattle::
	.string "There was a really somber guy\n"
	.string "over that way.$"

FiveIsland_MemorialPillar_Text_HaroldIntro::
	.string "I'm the youngest of the BIRD\n"
	.string "BROTHERS.\p"
	.string "The best thing about birds…\n"
	.string "It has to be the down.$"

FiveIsland_MemorialPillar_Text_HaroldDefeat::
	.string "Down is so comfy…\n"
	.string "It makes me drowsy…$"

FiveIsland_MemorialPillar_Text_HaroldPostBattle::
	.string "It fills me with happiness when\n"
	.string "bird POKéMON beg playfully…$"

FiveIsland_MemorialPillar_Text_ScrubScrub::
	.string "Scrub, scrub…$"

FiveIsland_MemorialPillar_Text_YourMonsLookHealthy::
	.string "Hello…\n"
	.string "Your POKéMON look healthy…$"

FiveIsland_MemorialPillar_Text_ThisIsWhereIBuriedMyOnix::
	.string "This is where I buried my ONIX…\n"
	.string "It was named TECTONIX…$"

FiveIsland_MemorialPillar_Text_HereLiesTectonixLemonadeOffering::
	.string "“Here lies TECTONIX” is engraved\n"
	.string "on a boulder.\p"
	.string "There is a LEMONADE placed as an\n"
	.string "offering in front of the grave.$"

FiveIsland_MemorialPillar_Text_LeaveAnotherLemonadeOffering::
	.string "Would you like to leave another\n"
	.string "LEMONADE as an offering?$"

FiveIsland_MemorialPillar_Text_PlacedCanOfLemonade::
	.string "{PLAYER} placed a can of LEMONADE\n"
	.string "in front of the grave.$"

FiveIsland_MemorialPillar_Text_ThankYouPleaseTakeThis::
	.string "Th-thank you…\p"
	.string "That was my TECTONIX's favorite\n"
	.string "drink…\p"
	.string "I don't even know you, but your\n"
	.string "act of kindness…\p"
	.string "It's uplifted me a little.\p"
	.string "Can you please take this as my\n"
	.string "thanks?$"

FiveIsland_MemorialPillar_Text_BeGoodToYourMonsToo::
	.string "Please be good to your POKéMON,\n"
	.string "too.$"

FiveIsland_MemorialPillar_Text_DontHaveRoomForIt::
	.string "If you don't have room for it,\n"
	.string "I'll hold it for you till next time.$"

FiveIsland_MemorialPillar_Text_StillHaveThingAsMyThanks::
	.string "Oh, it's you from that time…\p"
	.string "I still have that thing I wanted\n"
	.string "you to have as my thanks.$"

FiveIsland_MemorialPillar_Text_ScrubScrubTectonix::
	.string "Scrub, scrub…\p"
	.string "… … …\n"
	.string "TECTONIX…$"

FiveIsland_MemorialPillar_Text_HereLiesTectonix::
	.string "Boulders and rocks are neatly piled\n"
	.string "up as a cairn.\p"
	.string "“Here lies TECTONIX” is engraved\n"
	.string "on a boulder.$"


FiveIsland_MemorialPillar_EventScript_RayquazaTrigger::
        lockall
        goto_if_unset FLAG_SYS_GAME_CLEAR, FiveIsland_MemorialPillar_EventScript_RayquazaTriggerEnd
        goto_if_unset FLAG_UNLOCKED_WEATHER_TRIO, FiveIsland_MemorialPillar_EventScript_RayquazaTriggerEnd
        goto_if_set FLAG_FOUGHT_MEMORIAL_PILLAR_RAYQUAZA, FiveIsland_MemorialPillar_EventScript_RayquazaTriggerEnd
        applymovement LOCALID_PLAYER, Common_Movement_FaceUp
        waitmovement 0
        delay 20
        waitse
        playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
        message FiveIsland_MemorialPillar_Text_Rayquaza
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setvar VAR_LAST_TALKED, LOCALID_RAYQUAZA
        setwildbattle SPECIES_RAYQUAZA, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_MemorialPillar_EventScript_RayquazaGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_MemorialPillar_EventScript_RayquazaGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_MemorialPillar_EventScript_RayquazaRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_MemorialPillar_EventScript_RayquazaRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, FiveIsland_MemorialPillar_EventScript_RayquazaRan
        setflag FLAG_FOUGHT_MEMORIAL_PILLAR_RAYQUAZA
        setflag FLAG_HIDE_MEMORIAL_PILLAR_RAYQUAZA
        removeobject LOCALID_RAYQUAZA
        releaseall
        end

FiveIsland_MemorialPillar_EventScript_RayquazaGone::
        setflag FLAG_FOUGHT_MEMORIAL_PILLAR_RAYQUAZA
        setflag FLAG_HIDE_MEMORIAL_PILLAR_RAYQUAZA
        goto EventScript_RemoveStaticMon
        end

FiveIsland_MemorialPillar_EventScript_RayquazaRan::
        setflag FLAG_FOUGHT_MEMORIAL_PILLAR_RAYQUAZA
        setflag FLAG_HIDE_MEMORIAL_PILLAR_RAYQUAZA
        setvar VAR_0x8004, SPECIES_RAYQUAZA
        goto EventScript_MonFlewAway
        end

FiveIsland_MemorialPillar_EventScript_RayquazaTriggerEnd::
        releaseall
        end

FiveIsland_MemorialPillar_Text_Rayquaza::
        .string "Rayquaza!$"


FiveIsland_MemorialPillar_EventScript_TapuFini::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_TAPU_FINI, CRY_MODE_ENCOUNTER
        message FiveIsland_MemorialPillar_Text_TapuFini
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_TAPU_FINI, 70
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_MemorialPillar_EventScript_TapuFiniGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_MemorialPillar_EventScript_TapuFiniGone
        goto_if_eq VAR_RESULT, B_OUTCOME_RAN, FiveIsland_MemorialPillar_EventScript_TapuFiniRan
        goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, FiveIsland_MemorialPillar_EventScript_TapuFiniRan
        goto_if_eq VAR_RESULT, B_OUTCOME_MON_TELEPORTED, FiveIsland_MemorialPillar_EventScript_TapuFiniRan
        setflag FLAG_DEFEATED_TAPU_FINI
        setflag FLAG_HIDE_MEMORIAL_PILLAR_TAPU_FINI
        release
        end

FiveIsland_MemorialPillar_EventScript_TapuFiniGone::
        setflag FLAG_DEFEATED_TAPU_FINI
        setflag FLAG_HIDE_MEMORIAL_PILLAR_TAPU_FINI
        goto EventScript_RemoveStaticMon
        end

FiveIsland_MemorialPillar_EventScript_TapuFiniRan::
        setflag FLAG_DEFEATED_TAPU_FINI
        setflag FLAG_HIDE_MEMORIAL_PILLAR_TAPU_FINI
        setvar VAR_0x8004, SPECIES_TAPU_FINI
        goto EventScript_MonFlewAway
        end

FiveIsland_MemorialPillar_Text_TapuFini::
        .string "Tapu Fini!$"


FiveIsland_MemorialPillar_EventScript_Fezandipiti::
        lock
        faceplayer
        waitse
        playmoncry SPECIES_FEZANDIPITI, CRY_MODE_ENCOUNTER
        message FiveIsland_MemorialPillar_Text_Fezandipiti
        waitmessage
        waitmoncry
        delay 20
        playbgm MUS_RG_ENCOUNTER_GYM_LEADER, 0
        waitbuttonpress
        setwildbattle SPECIES_FEZANDIPITI, 80
        setflag FLAG_SYS_CTRL_OBJ_DELETE
        special BattleSetup_StartLegendaryBattle
        clearflag FLAG_SYS_CTRL_OBJ_DELETE
        specialvar VAR_RESULT, GetBattleOutcome
        goto_if_eq VAR_RESULT, B_OUTCOME_WON, FiveIsland_MemorialPillar_EventScript_FezandipitiGone
        goto_if_eq VAR_RESULT, B_OUTCOME_CAUGHT, FiveIsland_MemorialPillar_EventScript_FezandipitiGone
        release
        end

FiveIsland_MemorialPillar_EventScript_FezandipitiGone::
        setflag FLAG_DEFEATED_FEZANDIPITI
        setflag FLAG_HIDE_MEMORIAL_PILLAR_FEZANDIPITI
        removeobject LOCALID_FEZANDIPITI
        release
        end

FiveIsland_MemorialPillar_Text_Fezandipiti::
        .string "Fezandipiti!$"
