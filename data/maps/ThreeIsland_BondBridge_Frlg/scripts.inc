ThreeIsland_BondBridge_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ThreeIsland_BondBridge_OnTransition
	.byte 0

ThreeIsland_BondBridge_OnTransition::
        setflag FLAG_HIDE_ALT_RED_BOND_BRIDGE
        setflag FLAG_HIDE_OAK_BOND_BRIDGE

        goto_if_unset FLAG_DEFEATED_RAINBOW_CAVE_DUO, ThreeIsland_BondBridge_OnTransitionReturn
        goto_if_unset FLAG_DEFEATED_BLUE_VIRIDIAN_LORE, ThreeIsland_BondBridge_OnTransitionReturn

        goto_if_unset FLAG_DEFEATED_ALT_RED_BOND_BRIDGE, ThreeIsland_BondBridge_OnTransitionShowRedAndOak
        goto_if_unset FLAG_GOT_PIKACHU_KALOS_FROM_OAK, ThreeIsland_BondBridge_OnTransitionShowOak

        goto ThreeIsland_BondBridge_OnTransitionReturn

ThreeIsland_BondBridge_OnTransitionShowRedAndOak::
        clearflag FLAG_HIDE_ALT_RED_BOND_BRIDGE
        clearflag FLAG_HIDE_OAK_BOND_BRIDGE
        goto ThreeIsland_BondBridge_OnTransitionReturn

ThreeIsland_BondBridge_OnTransitionShowOak::
        clearflag FLAG_HIDE_OAK_BOND_BRIDGE

ThreeIsland_BondBridge_OnTransitionReturn::
        end

ThreeIsland_BondBridge_EventScript_BerryForestSign::
	msgbox ThreeIsland_BondBridge_Text_BerryForestAhead, MSGBOX_SIGN
	end

ThreeIsland_BondBridge_EventScript_BondBridgeSign::
	msgbox ThreeIsland_BondBridge_Text_BondBridgeSign, MSGBOX_SIGN
	end

ThreeIsland_BondBridge_Text_NikkiIntro::
	.string "The salty tang of the sea…\n"
	.string "It tickles my heart.$"

ThreeIsland_BondBridge_Text_NikkiDefeat::
	.string "…Sniff, sniff…\n"
	.string "Something smells unpleasant…$"

ThreeIsland_BondBridge_Text_NikkiPostBattle::
	.string "Perhaps that reek is your sweaty\n"
	.string "POKéMON's body odor…$"

ThreeIsland_BondBridge_Text_VioletIntro::
	.string "Where are you off to in such\n"
	.string "a hurry?$"

ThreeIsland_BondBridge_Text_VioletDefeat::
	.string "You're raising some wonderful\n"
	.string "POKéMON.$"

ThreeIsland_BondBridge_Text_VioletPostBattle::
	.string "If you keep going this way, you'll\n"
	.string "eventually reach BERRY FOREST.$"

ThreeIsland_BondBridge_Text_AmiraIntro::
	.string "My mommy said that I can't swim\n"
	.string "without my float ring.$"

ThreeIsland_BondBridge_Text_AmiraDefeat::
	.string "Waaah!\n"
	.string "Waaah!$"

ThreeIsland_BondBridge_Text_AmiraPostBattle::
	.string "This year, I'm going to finally\n"
	.string "learn how to swim!$"

ThreeIsland_BondBridge_Text_AlexisIntro::
	.string "Yay, yay!\n"
	.string "POKéMON!$"

ThreeIsland_BondBridge_Text_AlexisDefeat::
	.string "What happens now?$"

ThreeIsland_BondBridge_Text_AlexisPostBattle::
	.string "Did I just win?\n"
	.string "Or did I lose?$"

ThreeIsland_BondBridge_Text_TishaIntro::
	.string "Oh, no, don't come here!\n"
	.string "Please, stay away from me!$"

ThreeIsland_BondBridge_Text_TishaDefeat::
	.string "Okay, you've won!\n"
	.string "Now will you please go away?$"

ThreeIsland_BondBridge_Text_TishaPostBattle::
	.string "A POKéMON bit through my \n"
	.string "swimsuit.\p"
	.string "I can't get out of the water!$"

ThreeIsland_BondBridge_Text_JoyIntro::
	.string "JOY: We'll teach you what our\n"
	.string "favorite POKéMON is!$"

ThreeIsland_BondBridge_Text_JoyDefeat::
	.string "JOY: Ohh…\n"
	.string "MEG!$"

ThreeIsland_BondBridge_Text_JoyPostBattle::
	.string "JOY: Wasn't that fun?\n"
	.string "I hope we can battle again!$"

ThreeIsland_BondBridge_Text_JoyNotEnoughMons::
	.string "JOY: I really want to battle with\n"
	.string "MEG.\p"
	.string "One POKéMON isn't enough.$"

ThreeIsland_BondBridge_Text_MegIntro::
	.string "MEG: We'll show you our favorite\n"
	.string "POKéMON.$"

ThreeIsland_BondBridge_Text_MegDefeat::
	.string "MEG: Ohh…\n"
	.string "JOY!$"

ThreeIsland_BondBridge_Text_MegPostBattle::
	.string "MEG: JOY, wasn't that fun?$"

ThreeIsland_BondBridge_Text_MegNotEnoughMons::
	.string "MEG: I want to battle together\n"
	.string "with JOY.\p"
	.string "One POKéMON isn't enough.$"

ThreeIsland_BondBridge_Text_BerryForestAhead::
	.string "BERRY FOREST AHEAD$"

ThreeIsland_BondBridge_Text_BondBridgeSign::
	.string "BOND BRIDGE\n"
	.string "Please be quiet when crossing.\p"
	.string "BERRY FOREST AHEAD$"



ThreeIsland_BondBridge_EventScript_RedSave::
        lockall
        faceplayer
        goto_if_set FLAG_DEFEATED_ALT_RED_BOND_BRIDGE, ThreeIsland_BondBridge_EventScript_RedSaveEnd
        msgbox ThreeIsland_BondBridge_Text_OakThanksAltRed
        msgbox ThreeIsland_BondBridge_Text_AltRedSilent
        msgbox ThreeIsland_BondBridge_Text_OakConfused
        trainerbattle_no_intro TRAINER_ALT_RED_BOND_BRIDGE, ThreeIsland_BondBridge_Text_AltRedDefeat
        setflag FLAG_DEFEATED_ALT_RED_BOND_BRIDGE
        setflag FLAG_HIDE_ALT_RED_BOND_BRIDGE
        removeobject LOCALID_RED_SAVE
        msgbox ThreeIsland_BondBridge_Text_OakAfterAltRed
        releaseall
        end

ThreeIsland_BondBridge_EventScript_RedSaveEnd::
        releaseall
        end

ThreeIsland_BondBridge_EventScript_SavedOak::
        lock
        faceplayer
        goto_if_unset FLAG_DEFEATED_ALT_RED_BOND_BRIDGE, ThreeIsland_BondBridge_EventScript_SavedOakBeforeBattle
        goto_if_set FLAG_GOT_PIKACHU_KALOS_FROM_OAK, ThreeIsland_BondBridge_EventScript_SavedOakDone
        msgbox ThreeIsland_BondBridge_Text_OakPikachu
        givemon SPECIES_PIKACHU_KALOS, 70
        setflag FLAG_GOT_PIKACHU_KALOS_FROM_OAK
        setflag FLAG_HIDE_OAK_BOND_BRIDGE
        removeobject LOCALID_SAVED_OAK
        release
        end

ThreeIsland_BondBridge_EventScript_SavedOakBeforeBattle::
        msgbox ThreeIsland_BondBridge_Text_OakBeforeBattle
        release
        end

ThreeIsland_BondBridge_EventScript_SavedOakDone::
        release
        end

ThreeIsland_BondBridge_Text_OakThanksAltRed::
        .string "OAK: Thank you...\p"
        .string "But...?$"

ThreeIsland_BondBridge_Text_AltRedSilent::
        .string "...$"

ThreeIsland_BondBridge_Text_OakConfused::
        .string "OAK: What...?$"

ThreeIsland_BondBridge_Text_AltRedDefeat::
        .string "...$"

ThreeIsland_BondBridge_Text_OakAfterAltRed::
        .string "OAK: What?!\p"
        .string "He just... disappeared.$"

ThreeIsland_BondBridge_Text_OakBeforeBattle::
        .string "OAK: Something is wrong...\p"
        .string "That Trainer looks exactly like\n"
        .string "you.$"

ThreeIsland_BondBridge_Text_OakPikachu::
        .string "OAK: Wait... look!\p"
        .string "That PIKACHU is still here.\p"
        .string "Pikachu...?\p"
        .string "And this...\n"
        .string "It's wearing its Trainer's cap.\p"
        .string "You should take care of it.\p"
        .string "I think it belongs with you now.$"
