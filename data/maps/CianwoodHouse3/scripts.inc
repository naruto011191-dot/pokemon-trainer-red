@ Johto V4: CianwoodHouse3, geografia; nessuna storia o NPC
CianwoodHouse3_MapScripts::
    .byte 0

CianwoodCity_EventScript_Kirk::
	lock
	faceplayer
	goto_if_set FLAG_CIANWOOD_SHUCKIE_RECEIVED, CianwoodHouse3_EventScript_ShuckieReceived
	msgbox CianwoodHouse3_Text_ShuckieOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CianwoodHouse3_EventScript_ShuckieDeclined
	specialvar VAR_RESULT, GiveCianwoodShuckie
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, CianwoodHouse3_EventScript_PartyFull
	setflag FLAG_CIANWOOD_SHUCKIE_RECEIVED
	playfanfare MUS_OBTAIN_ITEM
	message CianwoodHouse3_Text_ReceivedShuckie
	waitmessage
	waitfanfare
	waitbuttonpress
	closemessage
	release
	end

CianwoodHouse3_EventScript_PartyFull:
	msgbox CianwoodHouse3_Text_PartyFull, MSGBOX_DEFAULT
	release
	end

CianwoodHouse3_EventScript_ShuckieReceived:
	msgbox CianwoodHouse3_Text_ShuckieReceived, MSGBOX_DEFAULT
	release
	end

CianwoodHouse3_EventScript_ShuckieDeclined:
	msgbox CianwoodHouse3_Text_ShuckieDeclined, MSGBOX_DEFAULT
	release
	end

CianwoodHouse3_Text_ShuckieOffer:
	.string "I raised a SHUCKLE named SHUCKIE.\p"
	.string "I'd like it to see more of the\n"
	.string "world. Will you take it with you?$"

CianwoodHouse3_Text_ReceivedShuckie:
	.string "{PLAYER} received SHUCKIE!$"

CianwoodHouse3_Text_ShuckieReceived:
	.string "I hope SHUCKIE is enjoying the\n"
	.string "journey with you!$"

CianwoodHouse3_Text_ShuckieDeclined:
	.string "All right. Come back if you\n"
	.string "change your mind.$"

CianwoodHouse3_Text_PartyFull:
	.string "Make room in your party for\n"
	.string "SHUCKIE and come back.$"
