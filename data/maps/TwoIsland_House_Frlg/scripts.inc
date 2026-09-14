.equ CHECKED_MUSHROOMS,  FLAG_TEMP_1
.equ HAS_BIG_MUSHROOM,   FLAG_TEMP_2
.equ HAS_TINY_MUSHROOMS, FLAG_TEMP_3
.equ HAS_BOTH_MUSHROOMS, FLAG_TEMP_4

TwoIsland_House_Frlg_MapScripts::
	.byte 0

TwoIsland_House_EventScript_MoveManiac::
        lock
        faceplayer
        goto_if_set FLAG_RECEIVED_OGERPON_MASKS, TwoIsland_House_EventScript_OgerponMasksAlreadyReceived

        msgbox TwoIsland_House_Text_OgerponMasksIntro, MSGBOX_DEFAULT

        giveitem_msg TwoIsland_House_Text_ReceivedOgerponMask, ITEM_CORNERSTONE_MASK, 1
        giveitem_msg TwoIsland_House_Text_ReceivedOgerponMask, ITEM_WELLSPRING_MASK, 1
        giveitem_msg TwoIsland_House_Text_ReceivedOgerponMask, ITEM_HEARTHFLAME_MASK, 1

        setflag FLAG_RECEIVED_OGERPON_MASKS
        msgbox TwoIsland_House_Text_OgerponMasksAllGiven, MSGBOX_DEFAULT
        release
        end

TwoIsland_House_EventScript_OgerponMasksAlreadyReceived::
        msgbox TwoIsland_House_Text_OgerponMasksAlreadyReceived, MSGBOX_DEFAULT
        release
        end

TwoIsland_House_Text_OgerponMasksIntro::
        .string "I've collected some unusual\n"
        .string "masks during my travels.\p"
        .string "Take them. I think you'll find\n"
        .string "a better use for them.$"

TwoIsland_House_Text_ReceivedOgerponMask::
        .string "You received a mysterious mask!$"

TwoIsland_House_Text_OgerponMasksAllGiven::
        .string "Those masks are unlike anything\n"
        .string "I've ever seen.\p"
        .string "Take good care of them.$"

TwoIsland_House_Text_OgerponMasksAlreadyReceived::
        .string "I already gave you those strange\n"
        .string "masks I collected.$"

TwoIsland_House_Text_TeachMonMoveForMushroom::
	.string "I'm the POKéMON MOVE MANIAC.\p"
	.string "I know every single move that\n"
	.string "POKéMON learn growing up.\p"
	.string "I'm also a mushroom maniac.\p"
	.string "Bring me two TINYMUSHROOMS,\n"
	.string "or one BIG MUSHROOM.\p"
	.string "If you do that for me, I'll teach\n"
	.string "a move to one POKéMON.$"

TwoIsland_House_Text_WantMeToTeachMove::
	.string "Sniff, sniff…\n"
	.string "Hm! You smell of MUSHROOMS!\p"
	.string "Do you want me to teach a move\n"
	.string "to a POKéMON of yours?$"

TwoIsland_House_Text_TutorWhichMon::
	.string "Which POKéMON needs tutoring?$"

TwoIsland_House_Text_TeachWhichMove::
	.string "Which move should I teach?$"

TwoIsland_House_Text_NoMoveICanTeachThatMon::
	.string "Sorry…\p"
	.string "It doesn't appear as if I have a\n"
	.string "move I can teach that POKéMON.$"

TwoIsland_House_Text_IllNeedMushroomOrTwo::
	.string "Then, I'll need a MUSHROOM or two.\n"
	.string "What are you going to give me?$"

TwoIsland_House_Text_HandedOverTwoTinyMushrooms::
	.string "{PLAYER} handed over two\n"
	.string "TINYMUSHROOMS in exchange.$"

TwoIsland_House_Text_HandedOverOneBigMushroom::
	.string "{PLAYER} handed over one\n"
	.string "BIG MUSHROOM in exchange.$"

TwoIsland_House_Text_NeedMushroomOrTwoToLearnMove::
	.string "If your POKéMON need to learn a\n"
	.string "move, I need a MUSHROOM or two.$"

TwoIsland_House_Text_CantTeachAnEgg::
	.string "Hunh? There isn't a single move\n"
	.string "that I can teach an EGG.$"

