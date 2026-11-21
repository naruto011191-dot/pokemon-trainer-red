GoldenrodCity_FlowerShop_MapScripts::
    .byte 0

GoldenrodCity_FlowerShop_EventScript_Florist::
    lock
    faceplayer
    goto_if_set FLAG_GOLDENROD_FLOWER_CROWN_EEVEE_RECEIVED, GoldenrodCity_FlowerShop_EventScript_EeveeReceived
    givemon SPECIES_EEVEE_FLOWER_CROWN, 20, move1=MOVE_CHARM, shinyMode=SHINY_MODE_NEVER
    goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
    setflag FLAG_GOLDENROD_FLOWER_CROWN_EEVEE_RECEIVED
    copyvar VAR_0x8005, VAR_RESULT
    playfanfare MUS_OBTAIN_ITEM
    message GoldenrodCity_FlowerShop_Text_EeveeGift
    waitmessage
    waitfanfare
    waitbuttonpress
    setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_EEVEE_FLOWER_CROWN
    call_if_eq VAR_0x8005, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
    release
    end

GoldenrodCity_FlowerShop_EventScript_EeveeReceived:
    msgbox GoldenrodCity_FlowerShop_Text_EeveeReceived, MSGBOX_DEFAULT
    release
    end

GoldenrodCity_FlowerShop_Text_EeveeGift:
    .string "{PLAYER} received an EEVEE wearing\n"
    .string "a flower crown!$"

GoldenrodCity_FlowerShop_Text_EeveeReceived:
    .string "I hope EEVEE likes its new home!$"
