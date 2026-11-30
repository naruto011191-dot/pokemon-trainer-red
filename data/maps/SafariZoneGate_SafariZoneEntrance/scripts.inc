SafariZoneGate_SafariZoneEntrance_MapScripts::
	.byte 0

SafariZoneGate_SafariZoneEntrance_EventScript_WildAreaSign::
	msgbox SafariZoneGate_SafariZoneEntrance_Text_WildAreaSign, MSGBOX_SIGN
	end

SafariZoneGate_SafariZoneEntrance_Text_WildAreaSign:
	.string "WILD AREA\pLeft: WILD LAND\nRight: WILD ZONE$"

SafariZoneGate_SafariZoneEntrance_EventScript_WildLandSign::
	msgbox SafariZoneGate_SafariZoneEntrance_Text_WildLandSign, MSGBOX_SIGN
	end

SafariZoneGate_SafariZoneEntrance_Text_WildLandSign:
	.string "WILD LAND!\nAlpha Pokémon roam this area.$"

SafariZoneGate_SafariZoneEntrance_EventScript_WildZoneSign::
	msgbox SafariZoneGate_SafariZoneEntrance_Text_WildZoneSign, MSGBOX_SIGN
	end

SafariZoneGate_SafariZoneEntrance_Text_WildZoneSign:
	.string "WILD ZONE!\nSpot Pokémon in the wild!$"
