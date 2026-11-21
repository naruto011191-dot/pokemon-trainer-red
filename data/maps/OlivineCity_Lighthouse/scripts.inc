OlivineCity_Lighthouse_MapScripts::
	.byte 0

OlivineLighthouse_EventScript_1FSailor::
	msgbox OlivineLighthouse_Text_1FSailor, MSGBOX_NPC
	end

OlivineLighthouse_EventScript_Ampharos::
	lock
	faceplayer
	fadescreen FADE_TO_WHITE
	playse SE_M_THUNDERBOLT2
	waitse
	fadescreen FADE_FROM_WHITE
	playmoncry SPECIES_AMPHAROS, CRY_MODE_NORMAL
	msgbox OlivineLighthouse_Text_Ampharos, MSGBOX_DEFAULT
	waitmoncry
	setflag FLAG_OLIVINE_LIGHTHOUSE_AMPHAROS_FLASH
	release
	end

OlivineLighthouse_Text_1FSailor:
	.string "Watch your step on the way up.\n"
	.string "Trainers come here to battle!$"

OlivineLighthouse_Text_Ampharos:
	.string "AMPHY: Palu! Palulu!$"

OlivineLighthouse_EventScript_Huey::
	trainerbattle_single TRAINER_OLIVINE_LIGHTHOUSE_HUEY, OlivineLighthouse_Text_HueySeen, OlivineLighthouse_Text_HueyBeaten
	msgbox OlivineLighthouse_Text_HueyAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse_Text_HueySeen:
	.string "How about a battle with a sailor?$"

OlivineLighthouse_Text_HueyBeaten:
	.string "You got me!$"

OlivineLighthouse_Text_HueyAfter:
	.string "You have the makings of a sailor!$"

OlivineLighthouse_EventScript_GentlemanAlfred::
	trainerbattle_single TRAINER_OLIVINE_LIGHTHOUSE_ALFRED, OlivineLighthouse_Text_GentlemanAlfredSeen, OlivineLighthouse_Text_GentlemanAlfredBeaten
	msgbox OlivineLighthouse_Text_GentlemanAlfredAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse_Text_GentlemanAlfredSeen:
	.string "May I challenge you to a battle?$"

OlivineLighthouse_Text_GentlemanAlfredBeaten:
	.string "That was well played.$"

OlivineLighthouse_Text_GentlemanAlfredAfter:
	.string "The view is worth the climb.$"

OlivineLighthouse_EventScript_BirdKeeperTheo::
	trainerbattle_single TRAINER_OLIVINE_LIGHTHOUSE_THEO, OlivineLighthouse_Text_BirdKeeperTheoSeen, OlivineLighthouse_Text_BirdKeeperTheoBeaten
	msgbox OlivineLighthouse_Text_BirdKeeperTheoAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse_Text_BirdKeeperTheoSeen:
	.string "Can you keep up with my MURKROW?$"

OlivineLighthouse_Text_BirdKeeperTheoBeaten:
	.string "My MURKROW needs more practice.$"

OlivineLighthouse_Text_BirdKeeperTheoAfter:
	.string "I came to see AMPHY at work.$"

OlivineLighthouse_EventScript_SailorTerrell::
	trainerbattle_single TRAINER_OLIVINE_LIGHTHOUSE_TERRELL, OlivineLighthouse_Text_SailorTerrellSeen, OlivineLighthouse_Text_SailorTerrellBeaten
	msgbox OlivineLighthouse_Text_SailorTerrellAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse_Text_SailorTerrellSeen:
	.string "Ready to show me your strength?$"

OlivineLighthouse_Text_SailorTerrellBeaten:
	.string "Well fought!$"

OlivineLighthouse_Text_SailorTerrellAfter:
	.string "I visit the GYM whenever I dock.$"

OlivineLighthouse_EventScript_GentlemanPreston::
	trainerbattle_single TRAINER_OLIVINE_LIGHTHOUSE_PRESTON, OlivineLighthouse_Text_GentlemanPrestonSeen, OlivineLighthouse_Text_GentlemanPrestonBeaten
	msgbox OlivineLighthouse_Text_GentlemanPrestonAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse_Text_GentlemanPrestonSeen:
	.string "I train wherever I travel.\pMay I test my team\nagainst yours?$"

OlivineLighthouse_Text_GentlemanPrestonBeaten:
	.string "I still have much to learn.$"

OlivineLighthouse_Text_GentlemanPrestonAfter:
	.string "JASMINE used to train ROCK types\n"
	.string "like ONIX.$"

OlivineLighthouse_EventScript_SailorKent::
	trainerbattle_single TRAINER_OLIVINE_LIGHTHOUSE_KENT, OlivineLighthouse_Text_SailorKentSeen, OlivineLighthouse_Text_SailorKentBeaten
	msgbox OlivineLighthouse_Text_SailorKentAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse_Text_SailorKentSeen:
	.string "Got time for a quick battle?$"

OlivineLighthouse_Text_SailorKentBeaten:
	.string "You beat me fair and square.$"

OlivineLighthouse_Text_SailorKentAfter:
	.string "AMPHY's light guides ships home.$"

OlivineLighthouse_EventScript_LassConnie::
	trainerbattle_single TRAINER_OLIVINE_LIGHTHOUSE_CONNIE, OlivineLighthouse_Text_LassConnieSeen, OlivineLighthouse_Text_LassConnieBeaten
	msgbox OlivineLighthouse_Text_LassConnieAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse_Text_LassConnieSeen:
	.string "I came to see AMPHY.\nWant to battle before I go up?$"

OlivineLighthouse_Text_LassConnieBeaten:
	.string "I bet JASMINE would enjoy\n"
	.string "battling you, too!$"

OlivineLighthouse_Text_LassConnieAfter:
	.string "JASMINE takes good care of AMPHY.\n"
	.string "I like coming here to see it shine!$"

OlivineLighthouse_EventScript_SailorErnest::
	trainerbattle_single TRAINER_OLIVINE_LIGHTHOUSE_ERNEST, OlivineLighthouse_Text_SailorErnestSeen, OlivineLighthouse_Text_SailorErnestBeaten
	msgbox OlivineLighthouse_Text_SailorErnestAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse_Text_SailorErnestSeen:
	.string "I'm warming up to face JASMINE.\pHow about a battle?$"

OlivineLighthouse_Text_SailorErnestBeaten:
	.string "You're a tough one!$"

OlivineLighthouse_Text_SailorErnestAfter:
	.string "A GYM LEADER needs compassion\n"
	.string "as well as strength.$"

OlivineLighthouse_EventScript_BirdKeeperDenis::
	trainerbattle_single TRAINER_OLIVINE_LIGHTHOUSE_DENIS, OlivineLighthouse_Text_BirdKeeperDenisSeen, OlivineLighthouse_Text_BirdKeeperDenisBeaten
	msgbox OlivineLighthouse_Text_BirdKeeperDenisAfter, MSGBOX_AUTOCLOSE
	end

OlivineLighthouse_Text_BirdKeeperDenisSeen:
	.string "My bird POKéMON love\nthese heights!$"

OlivineLighthouse_Text_BirdKeeperDenisBeaten:
	.string "They've had enough for now.$"

OlivineLighthouse_Text_BirdKeeperDenisAfter:
	.string "My POKéMON learned FLY in\n"
	.string "CIANWOOD.$"
