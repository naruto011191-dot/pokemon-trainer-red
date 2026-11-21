@ Johto World LAB V2C: mappa geografica di test, senza NPC
OlivineCity_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_UpdateDayNightPokemon
    .byte 0

OlivineCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox OlivineCity_Text_YoungsterPokegear, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_Sailor2::
	lock
	faceplayer
	msgbox OlivineCity_Text_Sailor2, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_Sailor1::
	lock
	faceplayer
	msgbox OlivineCity_Text_Sailor1, MSGBOX_DEFAULT
	closemessage
	release
	end

OlivineCity_EventScript_Machoke::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_MACHOKE, CRY_MODE_NORMAL
	msgbox OlivineCity_Text_Machoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

OlivineCity_Text_YoungsterPokegear:
	.string "That thing you have--\n"
	.string "it's a POKéDEX, right?\l"
	.string "Wow, that's cool.$"

OlivineCity_Text_Sailor2:
	.string "The league has JASMINE\n"
	.string "pegged as the sixth\l"
	.string "strongest GYM LEADER!\p"
	.string "Hah! That's a load of crud.\p"
	.string "There's no way PRYCE could\n"
	.string "hurt JASMINE's STEEL-type\l"
	.string "POKéMON!\p"
	.string "Bureaucracy if you ask me.\p"
	.string "She's something to be feared,\n"
	.string "that's for sure!$"

OlivineCity_Text_Sailor1:
	.string "Dark roads are dangerous\n"
	.string "at night.\p"
	.string "But in the pitch-black of\n"
	.string "night, the sea is even more\l"
	.string "treacherous!\p"
	.string "Without the beacon of the\n"
	.string "LIGHTHOUSE to guide it,\l"
	.string "no ship can sail.$"

OlivineCity_Text_Machoke:
	.string "MACHOKE: CHO!$"

OlivineCity_EventScript_PirateSailor::
    lock
    faceplayer
    goto_if_set FLAG_OLIVINE_PIRATE_TOTODILE_CAUGHT, OlivineCity_EventScript_PirateSailorAfter
    setflag FLAG_OLIVINE_PIRATE_TOTODILE_UNLOCKED
    msgbox OlivineCity_Text_PirateSailor, MSGBOX_DEFAULT
    release
    end

OlivineCity_EventScript_PirateSailorAfter:
    msgbox OlivineCity_Text_PirateSailorAfter, MSGBOX_DEFAULT
    release
    end

OlivineCity_EventScript_PirateTotodile::
    lock
    faceplayer
    goto_if_unset FLAG_OLIVINE_PIRATE_TOTODILE_UNLOCKED, OlivineCity_EventScript_MeetPirateSailor
    setvar VAR_0x8004, PARTY_SIZE
    specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
    goto_if_eq VAR_RESULT, 0, OlivineCity_EventScript_PirateHealFirst
    playmoncry SPECIES_TOTODILE, CRY_MODE_NORMAL
    waitmoncry
    msgbox OlivineCity_Text_PirateOffer, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, OlivineCity_EventScript_PirateEnd
    closemessage
    setwildbattle SPECIES_TOTODILE_PIRATE, 20
    special PrepareOlivinePirateTotodileEncounter
    dowildbattle
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, OlivineCity_EventScript_PirateEnd
    setflag FLAG_OLIVINE_PIRATE_TOTODILE_CAUGHT
    removeobject VAR_LAST_TALKED

OlivineCity_EventScript_PirateEnd:
    release
    end

OlivineCity_EventScript_MeetPirateSailor:
    msgbox OlivineCity_Text_MeetPirateSailor, MSGBOX_DEFAULT
    release
    end

OlivineCity_EventScript_PirateHealFirst:
    msgbox OlivineCity_Text_PirateHealFirst, MSGBOX_DEFAULT
    release
    end

OlivineCity_Text_PirateSailor:
    .string "This little pirate washed ashore.\p"
    .string "If you want to catch TOTODILE,\n"
    .string "go ahead and give it a try!$"

OlivineCity_Text_PirateSailorAfter:
    .string "Take good care of that little\n"
    .string "pirate, will you?$"

OlivineCity_Text_MeetPirateSailor:
    .string "TOTODILE looks toward the sailor.$"

OlivineCity_Text_PirateHealFirst:
    .string "You'll need a POKéMON that can\n"
    .string "battle first.$"

OlivineCity_Text_PirateOffer:
    .string "Challenge the pirate TOTODILE?$"
