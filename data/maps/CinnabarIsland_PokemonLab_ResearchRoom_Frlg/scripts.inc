CinnabarIsland_PokemonLab_ResearchRoom_Frlg_MapScripts::
	.byte 0

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor::
        lock
        faceplayer
        goto_if_set FLAG_TUTOR_METRONOME, CinnabarLab_EventScript_MetronomeItemAlreadyGiven
        msgbox CinnabarLab_Text_MetronomeItemIntro, MSGBOX_DEFAULT
        checkitemspace ITEM_METRONOME
        goto_if_eq VAR_RESULT, FALSE, CinnabarLab_EventScript_MetronomeItemNoRoom
        giveitem_msg CinnabarLab_Text_ReceivedMetronome, ITEM_METRONOME
        setflag FLAG_TUTOR_METRONOME
        msgbox CinnabarLab_Text_MetronomeItemExplanation, MSGBOX_DEFAULT
        release
        end

CinnabarLab_EventScript_MetronomeItemAlreadyGiven::
        msgbox CinnabarLab_Text_MetronomeItemAlreadyGiven, MSGBOX_DEFAULT
        release
        end

CinnabarLab_EventScript_MetronomeItemNoRoom::
        msgbox CinnabarLab_Text_MetronomeItemNoRoom, MSGBOX_DEFAULT
        release
        end

CinnabarLab_Text_MetronomeItemIntro::
        .string "I used to study the move\n"
        .string "METRONOME.\p"
        .string "But this item has an interesting\n"
        .string "effect of its own. Take it!$"

CinnabarLab_Text_ReceivedMetronome::
        .string "{PLAYER} received the METRONOME!$"

CinnabarLab_Text_MetronomeItemExplanation::
        .string "The METRONOME powers up a move\n"
        .string "when it is used repeatedly.$"

CinnabarLab_Text_MetronomeItemAlreadyGiven::
        .string "Try using that METRONOME with\n"
        .string "a move you can repeat.$"

CinnabarLab_Text_MetronomeItemNoRoom::
        .string "Your BAG is full.\n"
        .string "Come back after making room.$"

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_Scientist::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_EeveeCanEvolveIntroThreeMons, MSGBOX_NPC
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_Computer::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_LegendaryBirdEmail, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_AmberPipe::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_AnAmberPipe, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_ResearchRoom_Text_EeveeCanEvolveIntroThreeMons::
	.string "EEVEE can evolve into one of three\n"
	.string "kinds of POKéMON.$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_LegendaryBirdEmail::
	.string "There's an e-mail message.\p"
	.string "… … …\p"
	.string "There are three legendary bird\n"
	.string "POKéMON.\p"
	.string "They are ARTICUNO, ZAPDOS, and\n"
	.string "MOLTRES.\p"
	.string "Their whereabouts are unknown.\p"
	.string "We plan to explore the cavern\n"
	.string "close to CERULEAN.\p"
	.string "From: POKéMON RESEARCH TEAM…$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_AnAmberPipe::
	.string "An amber pipe!$"

