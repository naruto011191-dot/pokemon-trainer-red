FuchsiaCity_House3_Frlg_MapScripts::
        .byte 0

FuchsiaCity_House3_EventScript_ReinsKeeper::
        lock
        faceplayer
        goto_if_unset FLAG_DEFEATED_NECROZMA_DAWN, FuchsiaCity_House3_EventScript_ReinsBeforeFinal
        goto_if_set FLAG_GOT_REINS_OF_UNITY_FUCHSIA, FuchsiaCity_House3_EventScript_ReinsAfterGift

        msgbox FuchsiaCity_House3_Text_LostKingdom
        giveitem_msg FuchsiaCity_House3_Text_ReceivedReinsOfUnity, ITEM_REINS_OF_UNITY, 1, MUS_RG_OBTAIN_KEY_ITEM
        setflag FLAG_GOT_REINS_OF_UNITY_FUCHSIA
        msgbox FuchsiaCity_House3_Text_ReinsMeaning
        release
        end

FuchsiaCity_House3_EventScript_ReinsBeforeFinal::
        msgbox FuchsiaCity_House3_Text_LostKingdomBeforeFinal
        release
        end

FuchsiaCity_House3_EventScript_ReinsAfterGift::
        msgbox FuchsiaCity_House3_Text_ReinsAfterGift
        release
        end

FuchsiaCity_House3_Text_LostKingdomBeforeFinal::
        .string "Long ago, I lived in a kingdom\n"
        .string "where kings, steeds and knights\l"
        .string "were all POKéMON.\p"
        .string "That days... But return,\n"
        .string "after your story end.$"

FuchsiaCity_House3_Text_LostKingdom::
        .string "Long ago, I lived in a kingdom\n"
        .string "where kings, steeds and knights\l"
        .string "were all POKéMON.\p"
        .string "Those days have faded into\n"
        .string "history...\p"
        .string "All that remains is this.$"

FuchsiaCity_House3_Text_ReceivedReinsOfUnity::
        .string "You received the REINS OF UNITY!$"

FuchsiaCity_House3_Text_ReinsMeaning::
        .string "Those reins once bound a king\n"
        .string "to its loyal steed.\p"
        .string "Perhaps they were waiting for\n"
        .string "someone like you.$"

FuchsiaCity_House3_Text_ReinsAfterGift::
        .string "The old kingdom is gone...\p"
        .string "But perhaps its story has not\n"
        .string "quite reached its end.$"
