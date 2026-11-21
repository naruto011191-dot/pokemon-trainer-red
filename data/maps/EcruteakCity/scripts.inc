EcruteakCity_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_UpdateDayNightPokemon
    .byte 0

EcruteakCity_EventScript_Vulpix::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VULPIX, CRY_MODE_NORMAL
	msgbox EcruteakCity_Text_Vulpix, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EcruteakCity_Text_Vulpix:
	.string "VULPIX: Vullll Pix!$"

EcruteakCity_EventScript_Eevee::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_EEVEE, CRY_MODE_NORMAL
	msgbox EcruteakCity_Text_Eevee, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EcruteakCity_Text_Eevee:
	.string "EEVEE: Veee!$"
