EcruteakCity_SageOffice1_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCity_SageOffice1_OnTransition
	.byte 0

EcruteakCity_SageOffice1_OnTransition:
	setflag FLAG_TEMP_1
	setflag FLAG_TEMP_2
	call_if_set FLAG_GOT_SILVER_FEATHER_FROM_KAREN, EcruteakCity_SageOffice1_ShowKaren
	call_if_defeated TRAINER_WHIRL_ISLANDS_KAREN, EcruteakCity_SageOffice1_ShowKaren
	call_if_set FLAG_GOT_RAINBOW_FEATHER_FROM_WILL, EcruteakCity_SageOffice1_ShowWill
	call_if_defeated TRAINER_TIN_TOWER_WILL, EcruteakCity_SageOffice1_ShowWill
	end

EcruteakCity_SageOffice1_ShowKaren:
	clearflag FLAG_TEMP_1
	return

EcruteakCity_SageOffice1_ShowWill:
	clearflag FLAG_TEMP_2
	return

EcruteakCity_SageOffice1_EventScript_Karen::
	goto_if_unset FLAG_GOT_SILVER_FEATHER_FROM_KAREN, EcruteakCity_SageOffice1_EventScript_KarenFeather
	cleartrainerflag TRAINER_WHIRL_ISLANDS_KAREN
	trainerbattle_single TRAINER_WHIRL_ISLANDS_KAREN, EcruteakCity_SageOffice1_Text_KarenChallenge, EcruteakCity_SageOffice1_Text_KarenDefeat
	release
	end

EcruteakCity_SageOffice1_EventScript_KarenFeather:
	lock
	faceplayer
	call WhirlIslands_LugiaChamber_EventScript_SilverFeather
	release
	end

EcruteakCity_SageOffice1_EventScript_Will::
	goto_if_unset FLAG_GOT_RAINBOW_FEATHER_FROM_WILL, EcruteakCity_SageOffice1_EventScript_WillFeather
	cleartrainerflag TRAINER_TIN_TOWER_WILL
	trainerbattle_single TRAINER_TIN_TOWER_WILL, EcruteakCity_SageOffice1_Text_WillChallenge, EcruteakCity_SageOffice1_Text_WillDefeat
	release
	end

EcruteakCity_SageOffice1_EventScript_WillFeather:
	lock
	faceplayer
	call TinTower_RoofDay_EventScript_RainbowFeather
	release
	end

EcruteakCity_SageOffice1_Text_KarenChallenge:
	.string "The sages had a few stories.\n"
	.string "I'm still sorting them out.\p"
	.string "In the meantime, fancy a rematch?$"

EcruteakCity_SageOffice1_Text_KarenDefeat:
	.string "You and your team fought well.$"

EcruteakCity_SageOffice1_Text_WillChallenge:
	.string "I've heard a few more stories\n"
	.string "about the tower.\p"
	.string "Shall we have another battle?$"

EcruteakCity_SageOffice1_Text_WillDefeat:
	.string "Your focus held to the very end.$"
