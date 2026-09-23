SevenIsland_TrainerTower_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_TrainerTower_OnTransition
	.byte 0

SevenIsland_TrainerTower_OnTransition::
	setvar VAR_MAP_SCENE_TRAINER_TOWER, 0
	end

SevenIsland_TrainerTower_EventScript_TrainerTowerSign::
	msgbox SevenIsland_TrainerTower_Text_TrainerTowerSign, MSGBOX_SIGN
	end

SevenIsland_TrainerTower_EventScript_TrainerTowerAheadSign::
	msgbox SevenIsland_TrainerTower_Text_TrainerTowerAhead, MSGBOX_SIGN
	end

SevenIsland_TrainerTower_Text_DarioIntro::
	.string "I sensed your approach.$"

SevenIsland_TrainerTower_Text_DarioDefeat::
	.string "Give up…$"

SevenIsland_TrainerTower_Text_DarioPostBattle::
	.string "In your future, I sense that you\n"
	.string "will meet many others.\p"
	.string "I think you will be linked to each\n"
	.string "other by a strange power.$"

SevenIsland_TrainerTower_Text_RodetteIntro::
	.string "Somewhere on this island, peculiar\n"
	.string "POKéMON are sleeping.$"

SevenIsland_TrainerTower_Text_RodetteDefeat::
	.string "What an amazing TRAINER!$"

SevenIsland_TrainerTower_Text_RodettePostBattle::
	.string "Somewhere on this island, peculiar\n"
	.string "POKéMON are sleeping.\p"
	.string "Could it be that they're waiting\n"
	.string "for you?$"

SevenIsland_TrainerTower_Text_TrainerTowerSign::
	.string "TRAINER TOWER ENTRANCE\n"
	.string "Rise to the Challenge, TRAINERS!$"

SevenIsland_TrainerTower_Text_TrainerTowerAhead::
	.string "TRAINER TOWER AHEAD$"


SevenIsland_TrainerTower_EventScript_KubfuGiver::
        lock
        faceplayer
        goto_if_unset FLAG_SYS_GAME_CLEAR, SevenIsland_TrainerTower_EventScript_KubfuNotReady
        goto_if_set FLAG_GOT_SECOND_KUBFU, SevenIsland_TrainerTower_EventScript_KubfuAlreadyReceived
        msgbox SevenIsland_TrainerTower_Text_KubfuGift
        givemon SPECIES_URSHIFU_RAPID_STRIKE, 25
        goto_if_eq VAR_RESULT, 0, SevenIsland_TrainerTower_EventScript_KubfuReceivedParty
        goto_if_eq VAR_RESULT, 1, SevenIsland_TrainerTower_EventScript_KubfuReceivedPC
        goto_if_eq VAR_RESULT, 2, Common_EventScript_NoMoreRoomForPokemon
        release
        end

SevenIsland_TrainerTower_EventScript_KubfuReceivedParty::
        bufferspeciesname STR_VAR_1, SPECIES_URSHIFU_RAPID_STRIKE
        playfanfare MUS_LEVEL_UP
        message SevenIsland_TrainerTower_Text_ReceivedKubfu
        waitmessage
        waitfanfare
        setflag FLAG_GOT_SECOND_KUBFU
        msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, SevenIsland_TrainerTower_EventScript_KubfuEnd
        call Common_EventScript_GetGiftMonPartySlot
        call Common_EventScript_NameReceivedPartyMon
        goto SevenIsland_TrainerTower_EventScript_KubfuEnd
        end

SevenIsland_TrainerTower_EventScript_KubfuReceivedPC::
        bufferspeciesname STR_VAR_1, SPECIES_URSHIFU_RAPID_STRIKE
        playfanfare MUS_LEVEL_UP
        message SevenIsland_TrainerTower_Text_ReceivedKubfu
        waitmessage
        waitfanfare
        setflag FLAG_GOT_SECOND_KUBFU
        msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, SevenIsland_TrainerTower_EventScript_KubfuTransferredPC
        call Common_EventScript_NameReceivedBoxMon
        goto SevenIsland_TrainerTower_EventScript_KubfuTransferredPC
        end

SevenIsland_TrainerTower_EventScript_KubfuTransferredPC::
        call Common_EventScript_TransferredToPC
        goto SevenIsland_TrainerTower_EventScript_KubfuEnd
        end

SevenIsland_TrainerTower_EventScript_KubfuNotReady::
        msgbox SevenIsland_TrainerTower_Text_KubfuNotReady
        release
        end

SevenIsland_TrainerTower_EventScript_KubfuAlreadyReceived::
        msgbox SevenIsland_TrainerTower_Text_KubfuAlreadyReceived
        release
        end

SevenIsland_TrainerTower_EventScript_KubfuEnd::
        release
        end

SevenIsland_TrainerTower_Text_KubfuGift::
        .string "You have proven your strength.\p"
        .string "My brother in SAFFRON CITY\n"
        .string "walks a different path.\p"
        .string "Here, I have refined the\n"
        .string "Way of Water.\p"
        .string "Now I entrust this URSHIFU\n"
        .string "to you. Carry its path onward!$"

SevenIsland_TrainerTower_Text_ReceivedKubfu::
        .string "{PLAYER} received {STR_VAR_1}!$"

SevenIsland_TrainerTower_Text_KubfuNotReady::
        .string "Your training is not yet complete.\p"
        .string "Return when you have proven\n"
        .string "yourself.$"

SevenIsland_TrainerTower_Text_KubfuAlreadyReceived::
        .string "URSHIFU has mastered the\n"
        .string "Way of Water.\p"
        .string "Its path is in your hands now.$"

SevenIsland_TrainerTower_GigaFactor::
        lock
        faceplayer
        msgbox SevenIsland_TrainerTower_Text_GigaFactorIntro, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, SevenIsland_TrainerTower_EventScript_GigaFactorEnd
        msgbox SevenIsland_TrainerTower_Text_GigaFactorChoose
        special ChoosePartyMon
        lock
        faceplayer
        goto_if_ge VAR_0x8004, PARTY_SIZE, SevenIsland_TrainerTower_EventScript_GigaFactorEnd
        givegigantamaxfactor VAR_0x8004
        goto_if_eq VAR_RESULT, 0, SevenIsland_TrainerTower_EventScript_GigaFactorCannot
        goto_if_eq VAR_RESULT, 2, SevenIsland_TrainerTower_EventScript_GigaFactorAlready
        playfanfare MUS_LEVEL_UP
        msgbox SevenIsland_TrainerTower_Text_GigaFactorSuccess
        waitfanfare
        release
        end

SevenIsland_TrainerTower_EventScript_GigaFactorCannot::
        msgbox SevenIsland_TrainerTower_Text_GigaFactorCannot
        release
        end

SevenIsland_TrainerTower_EventScript_GigaFactorAlready::
        msgbox SevenIsland_TrainerTower_Text_GigaFactorAlready
        release
        end

SevenIsland_TrainerTower_EventScript_GigaFactorEnd::
        release
        end

SevenIsland_TrainerTower_Text_GigaFactorIntro::
        .string "I study the mysterious energy\n"
        .string "of GIGANTAMAX.\p"
        .string "I can awaken the GIGANTAMAX\n"
        .string "FACTOR in compatible POKéMON.\p"
        .string "Would you like me to try?$"

SevenIsland_TrainerTower_Text_GigaFactorChoose::
        .string "Which POKéMON should receive\n"
        .string "the GIGANTAMAX FACTOR?$"

SevenIsland_TrainerTower_Text_GigaFactorCannot::
        .string "This POKéMON cannot\n"
        .string "GIGANTAMAX.$"

SevenIsland_TrainerTower_Text_GigaFactorAlready::
        .string "This POKéMON already has\n"
        .string "the GIGANTAMAX FACTOR.$"

SevenIsland_TrainerTower_Text_GigaFactorSuccess::
        .string "The strange energy reacted!\p"
        .string "This POKéMON now possesses\n"
        .string "the GIGANTAMAX FACTOR!$"
