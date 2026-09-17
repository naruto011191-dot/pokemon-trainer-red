@ Handled by data/scripts/day_care.inc

Route5_PokemonDayCare_Frlg_MapScripts::
	.byte 0

Route5_PokemonDayCare_Text_WantMeToRaiseMon::
        .string "I run a FRIENDSHIP CARE service.\p"
        .string "Would you like me to look after one\n"
        .string "of your POKéMON?$"

Route5_PokemonDayCare_Text_ComeAgain::
	.string "Come again.$"

Route5_PokemonDayCare_Text_WhichMonShouldIRaise::
        .string "Which POKéMON should I look after?$"

Route5_PokemonDayCare_Text_ComeAnytimeYouLike::
	.string "Fine.\n"
	.string "Come anytime you like.$"

Route5_PokemonDayCare_Text_LookAfterMonForAWhile::
        .string "Fine, I'll spend some time with\n"
        .string "your {STR_VAR_1}.$"

Route5_PokemonDayCare_Text_ComeSeeMeInAWhile::
        .string "Come see me again after a while.$"

Route5_PokemonDayCare_Text_MonNeedsToSpendMoreTime::
        .string "You're back already?\p"
        .string "Your {STR_VAR_1} needs to spend\n"
        .string "some more time with me.$"

Route5_PokemonDayCare_Text_OweMeXForMonsReturn::
        .string "That will be ¥{STR_VAR_2} for looking\n"
        .string "after your POKéMON.$"

Route5_PokemonDayCare_Text_ThankYouHeresMon::
        .string "Thank you!\n"
        .string "Here's your POKéMON.$"

Route5_PokemonDayCare_Text_PlayerGotMonBack::
        .string "{PLAYER} got {STR_VAR_1} back\n"
        .string "from the FRIENDSHIP CARE.$"

Route5_PokemonDayCare_Text_OnlyHaveOneMonWithYou::
	.string "Oh? You only have one POKéMON\n"
	.string "with you.$"

Route5_PokemonDayCare_Text_WhatWillYouBattleWith::
	.string "If you leave me that POKéMON,\n"
	.string "what will you battle with?$"

Route5_PokemonDayCare_Text_MonHasGrownByXLevels::
        .string "Your {STR_VAR_1} seems much closer\n"
        .string "to you now.\p"
        .string "Its friendship has grown by\n"
        .string "{STR_VAR_2} points.$"

Route5_PokemonDayCare_Text_YouveGotNoRoomForIt::
	.string "You can't take this POKéMON back\n"
	.string "if you've got no room for it.$"

Route5_PokemonDayCare_Text_DontHaveEnoughMoney::
	.string "You don't have enough money.$"

Route5_PokemonDayCare_Text_WantMeToTakeALookAtYours::
	.string "きみの\n"
	.string "みてみるかね？$"

Route5_PokemonDayCare_Text_CantAcceptMonWithHM::
	.string "わるいけど　ひでんのわざを　もった\n"
	.string "ポケモンは　あずかれないなぁ$"

Route5_PokemonDayCare_EventScript_LegendaryShop::
        lock
        faceplayer
        message gText_HowMayIServeYou
        waitmessage
        pokemart Route5_PokemonDayCare_LegendaryItems
        msgbox gText_PleaseComeAgain
        release
        end

        .align 2
Route5_PokemonDayCare_LegendaryItems::
        .2byte ITEM_SOUL_DEW
        .2byte ITEM_ADAMANT_ORB
        .2byte ITEM_LUSTROUS_ORB
        .2byte ITEM_GRISEOUS_ORB
        .2byte ITEM_ADAMANT_CRYSTAL
        .2byte ITEM_GRISEOUS_CORE
        .2byte ITEM_LUSTROUS_GLOBE
        .2byte ITEM_NONE

Route5_PokemonDayCare_EventScript_Kangaskhan::
        lock
        faceplayer
        msgbox Route5_PokemonDayCare_Text_Kangaskhan, MSGBOX_DEFAULT
        release
        end

Route5_PokemonDayCare_Text_Kangaskhan::
        .string "KANGASKHAN: Kanga! Kanga!$"

