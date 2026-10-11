FourIsland_House1_Frlg_MapScripts::
	.byte 0

FourIsland_House1_EventScript_FatMan::
	msgbox FourIsland_House1_Text_YoureAwfullyHeavy, MSGBOX_NPC
	end

FourIsland_House1_Text_YoureAwfullyHeavy::
	.string "There! Boing!\n"
	.string "You're awfully heavy!$"

FourIsland_House1_EventScript_ProtectivePadsGift::
        lock
        faceplayer
        goto_if_set FLAG_TUTOR_BODY_SLAM, FourIsland_House1_EventScript_ProtectivePadsAlreadyGiven
        msgbox FourIsland_House1_Text_ProtectivePadsIntro, MSGBOX_DEFAULT
        checkitemspace ITEM_PROTECTIVE_PADS
        goto_if_eq VAR_RESULT, FALSE, FourIsland_House1_EventScript_ProtectivePadsNoRoom
        giveitem_msg FourIsland_House1_Text_ReceivedProtectivePads, ITEM_PROTECTIVE_PADS
        setflag FLAG_TUTOR_BODY_SLAM
        msgbox FourIsland_House1_Text_ProtectivePadsExplanation, MSGBOX_DEFAULT
        release
        end

FourIsland_House1_EventScript_ProtectivePadsAlreadyGiven::
        msgbox FourIsland_House1_Text_ProtectivePadsAlreadyGiven, MSGBOX_DEFAULT
        release
        end

FourIsland_House1_EventScript_ProtectivePadsNoRoom::
        msgbox FourIsland_House1_Text_ProtectivePadsNoRoom, MSGBOX_DEFAULT
        release
        end

FourIsland_House1_Text_ProtectivePadsIntro::
        .string "Close combat can be risky.\n"
        .string "Sometimes touching the foe hurts.\p"
        .string "Take these. They'll protect your\n"
        .string "POKéMON from contact effects.$"

FourIsland_House1_Text_ReceivedProtectivePads::
        .string "{PLAYER} received PROTECTIVE PADS!$"

FourIsland_House1_Text_ProtectivePadsExplanation::
        .string "PROTECTIVE PADS protect the holder\n"
        .string "from effects caused by contact.$"

FourIsland_House1_Text_ProtectivePadsAlreadyGiven::
        .string "Those PROTECTIVE PADS are handy\n"
        .string "for physical attackers.$"

FourIsland_House1_Text_ProtectivePadsNoRoom::
        .string "Your BAG is full.\n"
        .string "Come back after making room.$"

