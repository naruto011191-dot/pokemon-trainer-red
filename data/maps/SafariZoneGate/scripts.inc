SafariZoneGate_MapScripts::
    .byte 0

SafariZoneGate_EventScript_HiddenForestSign::
    msgbox SafariZoneGate_Text_HiddenForestSign, MSGBOX_SIGN
    end

SafariZoneGate_EventScript_WildAreaSign::
    msgbox SafariZoneGate_Text_WildAreaSign, MSGBOX_SIGN
    end

SafariZoneGate_EventScript_Silent::
	msgbox SafariZoneGate_Text_Silent, MSGBOX_NPC
	end

SafariZoneGate_Text_Silent:
	.string "…\pI come here for the quiet.$"

SafariZoneGate_EventScript_WorkerM::
	msgbox SafariZoneGate_Text_WorkerM, MSGBOX_NPC
	end

SafariZoneGate_Text_WorkerM:
	.string "The WILD AREA feels like another\ncountry to me.$"

SafariZoneGate_EventScript_Girl::
	msgbox SafariZoneGate_Text_Girl, MSGBOX_NPC
	end

SafariZoneGate_Text_Girl:
	.string "I've always wanted to catch my first\nPOKéMON in the WILD AREA.$"

SafariZoneGate_EventScript_Engineer::
	msgbox SafariZoneGate_Text_Engineer, MSGBOX_NPC
	end

SafariZoneGate_Text_Engineer:
	.string "I spent all day looking for POKéMON\nin the WILD AREA!\pMy JIGGLYPUFF got tired of waiting.$"

SafariZoneGate_EventScript_SlowpokeLady::
	msgbox SafariZoneGate_Text_SlowpokeLady, MSGBOX_NPC
	end

SafariZoneGate_Text_SlowpokeLady:
	.string "Nothing is cuter than SLOWPOKE.\pPeople say we look alike!$"

SafariZoneGate_EventScript_Butterfree::
	lock
	faceplayer
	playmoncry SPECIES_BUTTERFREE, CRY_MODE_NORMAL
	msgbox SafariZoneGate_Text_Butterfree, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SafariZoneGate_Text_Butterfree:
	.string "BUTTERFREE: Freee!$"

SafariZoneGate_EventScript_Slowpoke::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox SafariZoneGate_Text_Slowpoke, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SafariZoneGate_Text_Slowpoke:
	.string "SLOWPOKE: Slooow…$"

SafariZoneGate_EventScript_Kangaskhan::
	lock
	faceplayer
	playmoncry SPECIES_KANGASKHAN, CRY_MODE_NORMAL
	msgbox SafariZoneGate_Text_Kangaskhan, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SafariZoneGate_Text_Kangaskhan:
	.string "KANGASKHAN: Kangaa!$"

SafariZoneGate_EventScript_Jigglypuff::
	lock
	faceplayer
	playmoncry SPECIES_JIGGLYPUFF, CRY_MODE_NORMAL
	msgbox SafariZoneGate_Text_Jigglypuff, MSGBOX_DEFAULT
	waitmoncry
	release
	end

SafariZoneGate_Text_Jigglypuff:
	.string "JIGGLYPUFF: Jiggly!$"
