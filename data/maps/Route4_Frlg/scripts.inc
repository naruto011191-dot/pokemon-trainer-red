Route4_Frlg_MapScripts::
	.byte 0

Route4_EventScript_Unused::
	end

Route4_EventScript_Woman::
	msgbox Route4_Text_TrippedOverGeodude, MSGBOX_NPC
	end

Route4_EventScript_MtMoonSign::
	msgbox Route4_Text_MtMoonEntrance, MSGBOX_SIGN
	end

Route4_EventScript_RouteSign::
	msgbox Route4_Text_RouteSign, MSGBOX_SIGN
	end

Route4_Text_TrippedOverGeodude::
	.string "Ouch! I tripped over a rocky\n"
	.string "POKéMON, GEODUDE!$"

Route4_Text_CrissyIntro::
	.string "I came to MT. MOON in search of\n"
	.string "mushroom POKéMON.$"

Route4_Text_CrissyDefeat::
	.string "After all I did to catch them!$"

Route4_Text_CrissyPostBattle::
	.string "There might not be any more\n"
	.string "mushrooms here.\p"
	.string "I think I got them all.$"

Route4_Text_MtMoonEntrance::
	.string "MT. MOON\n"
	.string "Tunnel Entrance$"

Route4_Text_RouteSign::
	.string "ROUTE 4\n"
	.string "MT. MOON - CERULEAN CITY$"

Text_MegaPunchTeach::
	.string "A punch of roaring ferocity!\p"
	.string "Packed with destructive power!\p"
	.string "When the chips are down,\n"
	.string "MEGA PUNCH is the ultimate attack!\l"
	.string "You agree, yes?\p"
	.string "Now!\n"
	.string "Let me teach it to your POKéMON!$"

Text_MegaPunchDeclined::
	.string "You'll be back when you understand\n"
	.string "the worth of MEGA PUNCH.$"

Text_MegaPunchWhichMon::
	.string "Fine!\n"
	.string "Which POKéMON will learn it?$"

Text_MegaPunchTaught::
	.string "Now, we are comrades in the way of\n"
	.string "punching!\p"
	.string "You should go before you're seen\n"
	.string "by the misguided fool who trains\l"
	.string "only his silly kicking over there.$"

Text_MegaKickTeach::
	.string "A kick of brutal ferocity!\p"
	.string "Packed with destructive power!\p"
	.string "When you get right down to it,\n"
	.string "MEGA KICK is the ultimate attack!\l"
	.string "Don't you agree?\p"
	.string "Okay!\n"
	.string "I'll teach it to your POKéMON!$"

Text_MegaKickDeclined::
	.string "You'll come crawling back when you\n"
	.string "realize the value of MEGA KICK.$"

Text_MegaKickWhichMon::
	.string "All right!\n"
	.string "Which POKéMON wants to learn it?$"

Text_MegaKickTaught::
	.string "Now, we are soul mates in the way\n"
	.string "of kicking!\p"
	.string "You should run before you're seen\n"
	.string "by the deluded nitwit who trains\l"
	.string "only simple punching over there.$"

Route4_Text_PeopleLikeAndRespectBrock::
	.string "Oh, wow, that's the BOULDERBADGE!\n"
	.string "You got it from BROCK, didn't you?\p"
	.string "BROCK is cool. He's not just tough.\n"
	.string "People like and respect him.\p"
	.string "I want to become a GYM LEADER\n"
	.string "like him.$"
Route4_EventScript_FlameOrbGift::
        lock
        faceplayer
        goto_if_set FLAG_TUTOR_MEGA_PUNCH, Route4_EventScript_FlameOrbAlreadyGiven
        msgbox Route4_Text_FlameOrbIntro, MSGBOX_DEFAULT
        checkitemspace ITEM_FLAME_ORB
        goto_if_eq VAR_RESULT, FALSE, Route4_EventScript_FlameOrbNoRoom
        giveitem_msg Route4_Text_ReceivedFlameOrb, ITEM_FLAME_ORB
        setflag FLAG_TUTOR_MEGA_PUNCH
        msgbox Route4_Text_FlameOrbExplanation, MSGBOX_DEFAULT
        release
        end

Route4_EventScript_FlameOrbAlreadyGiven::
        msgbox Route4_Text_FlameOrbAlreadyGiven, MSGBOX_DEFAULT
        release
        end

Route4_EventScript_FlameOrbNoRoom::
        msgbox Route4_Text_OrbNoRoom, MSGBOX_DEFAULT
        release
        end

Route4_Text_FlameOrbIntro::
        .string "A real fighter can turn even\n"
        .string "pain into strength.\p"
        .string "Take this FLAME ORB and see\n"
        .string "what you can do with it.$"

Route4_Text_ReceivedFlameOrb::
        .string "{PLAYER} received the FLAME ORB!$"

Route4_Text_FlameOrbExplanation::
        .string "The FLAME ORB burns its holder\n"
        .string "during battle.$"

Route4_Text_FlameOrbAlreadyGiven::
        .string "Use that FLAME ORB wisely.\n"
        .string "A burn isn't always a weakness.$"


Route4_EventScript_ToxicOrbGift::
        lock
        faceplayer
        goto_if_set FLAG_TUTOR_MEGA_KICK, Route4_EventScript_ToxicOrbAlreadyGiven
        msgbox Route4_Text_ToxicOrbIntro, MSGBOX_DEFAULT
        checkitemspace ITEM_TOXIC_ORB
        goto_if_eq VAR_RESULT, FALSE, Route4_EventScript_ToxicOrbNoRoom
        giveitem_msg Route4_Text_ReceivedToxicOrb, ITEM_TOXIC_ORB
        setflag FLAG_TUTOR_MEGA_KICK
        msgbox Route4_Text_ToxicOrbExplanation, MSGBOX_DEFAULT
        release
        end

Route4_EventScript_ToxicOrbAlreadyGiven::
        msgbox Route4_Text_ToxicOrbAlreadyGiven, MSGBOX_DEFAULT
        release
        end

Route4_EventScript_ToxicOrbNoRoom::
        msgbox Route4_Text_OrbNoRoom, MSGBOX_DEFAULT
        release
        end

Route4_Text_ToxicOrbIntro::
        .string "Strength isn't only about\n"
        .string "hitting hard.\p"
        .string "Take this TOXIC ORB. Some\n"
        .string "POKéMON can exploit its poison.$"

Route4_Text_ReceivedToxicOrb::
        .string "{PLAYER} received the TOXIC ORB!$"

Route4_Text_ToxicOrbExplanation::
        .string "The TOXIC ORB badly poisons its\n"
        .string "holder during battle.$"

Route4_Text_ToxicOrbAlreadyGiven::
        .string "That TOXIC ORB is dangerous,\n"
        .string "but useful in the right hands.$"

Route4_Text_OrbNoRoom::
        .string "Your BAG is full.\n"
        .string "Come back after making room.$"
