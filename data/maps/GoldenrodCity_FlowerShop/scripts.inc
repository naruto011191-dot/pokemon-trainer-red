GoldenrodCity_FlowerShop_MapScripts::
    .byte 0

GoldenrodCity_FlowerShop_EventScript_Florist::
    lock
    faceplayer
    message gText_HowMayIServeYou
    waitmessage
    pokemart GoldenrodCity_FlowerShop_Mints
    msgbox gText_PleaseComeAgain
    release
    end

    .align 2
GoldenrodCity_FlowerShop_Mints:
    .2byte ITEM_LONELY_MINT
    .2byte ITEM_ADAMANT_MINT
    .2byte ITEM_NAUGHTY_MINT
    .2byte ITEM_BRAVE_MINT
    .2byte ITEM_BOLD_MINT
    .2byte ITEM_IMPISH_MINT
    .2byte ITEM_LAX_MINT
    .2byte ITEM_RELAXED_MINT
    .2byte ITEM_MODEST_MINT
    .2byte ITEM_MILD_MINT
    .2byte ITEM_RASH_MINT
    .2byte ITEM_QUIET_MINT
    .2byte ITEM_CALM_MINT
    .2byte ITEM_GENTLE_MINT
    .2byte ITEM_CAREFUL_MINT
    .2byte ITEM_SASSY_MINT
    .2byte ITEM_TIMID_MINT
    .2byte ITEM_HASTY_MINT
    .2byte ITEM_JOLLY_MINT
    .2byte ITEM_NAIVE_MINT
    .2byte ITEM_SERIOUS_MINT
    .2byte ITEM_NONE
