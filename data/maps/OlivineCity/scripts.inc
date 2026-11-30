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
    msgbox OlivineCity_Text_PirateOffer, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, OlivineCity_EventScript_PirateEnd
    checkitemspace ITEM_BLACK_SLUDGE
    goto_if_eq VAR_RESULT, FALSE, OlivineCity_EventScript_PirateBagFull
    closemessage
    trainerbattle_single TRAINER_OLIVINE_PIRATE_SAILOR, OlivineCity_Text_PirateSailor, OlivineCity_Text_PirateSailorBeaten, OlivineCity_EventScript_PirateReward
    release
    end

OlivineCity_EventScript_PirateReward:
    specialvar VAR_RESULT, GetBattleOutcome
    goto_if_ne VAR_RESULT, B_OUTCOME_WON, OlivineCity_EventScript_PirateEnd
    giveitem ITEM_BLACK_SLUDGE
    removeobject LOCALID_SPECIAL_PIRATE

OlivineCity_EventScript_PirateEnd:
    release
    end

OlivineCity_EventScript_PirateSailorAfter:
    msgbox OlivineCity_Text_PirateSailorAfter, MSGBOX_DEFAULT
    goto OlivineCity_EventScript_PirateEnd

OlivineCity_EventScript_PirateBagFull:
    msgbox OlivineCity_Text_PirateBagFull, MSGBOX_DEFAULT
    goto OlivineCity_EventScript_PirateEnd

OlivineCity_EventScript_PirateTotodile::
    lock
    faceplayer
    playmoncry SPECIES_TOTODILE, CRY_MODE_NORMAL
    msgbox OlivineCity_Text_PirateTotodile, MSGBOX_DEFAULT
    waitmoncry
    release
    end

OlivineCity_Text_PirateOffer:
    .string "Want to battle my pirate TOTODILE?$"

OlivineCity_Text_PirateSailor:
    .string "Let's show you what this little\npirate can do!$"

OlivineCity_Text_PirateSailorBeaten:
    .string "You beat my little pirate!$"

OlivineCity_Text_PirateSailorAfter:
    .string "My little pirate is resting up.$"

OlivineCity_Text_PirateBagFull:
    .string "Make room in your Bag first.\nI've got a prize for the winner!$"

OlivineCity_Text_PirateTotodile:
    .string "TOTODILE: Toto!$"
