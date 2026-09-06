CeladonCity_Hotel_Frlg_MapScripts::
	.byte 0

CeladonCity_Hotel_EventScript_Receptionist::
	msgbox CeladonCity_Hotel_Text_ThisHotelIsForPeople, MSGBOX_NPC
	end

CeladonCity_Hotel_EventScript_Beauty::
	msgbox CeladonCity_Hotel_Text_OnVacationWithBrotherAndBoyfriend, MSGBOX_NPC
	end

CeladonCity_Hotel_EventScript_BeautyBoyfriend::
	msgbox CeladonCity_Hotel_Text_WhyDidSheBringBrother, MSGBOX_NPC
	end

CeladonCity_Hotel_EventScript_BeautyBrother::
	msgbox CeladonCity_Hotel_Text_SisBroughtMeOnVacation, MSGBOX_NPC
	end

CeladonCity_Hotel_Text_ThisHotelIsForPeople::
	.string "POKéMON?\n"
	.string "No, this is a hotel for people.\p"
	.string "We're full up, unfortunately.$"

CeladonCity_Hotel_Text_OnVacationWithBrotherAndBoyfriend::
	.string "I'm on vacation with my brother and\n"
	.string "boyfriend.\p"
	.string "CELADON is such a pretty city!$"

CeladonCity_Hotel_Text_WhyDidSheBringBrother::
	.string "Why?\n"
	.string "Why did she bring her brother?$"

CeladonCity_Hotel_Text_SisBroughtMeOnVacation::
	.string "Yippee! I'm on vacation!\n"
	.string "My sis brought me along! Awesome!$"

CeladonCity_Hotel_EventScript_Cosplay::
        lock
        faceplayer
        special Special_HasCosplayPikachu
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_Hotel_EventScript_NoCosplayPikachu
        msgbox CeladonCity_Hotel_Text_ChooseCosplay, MSGBOX_DEFAULT
        multichoice 0, 0, MULTI_COSPLAY_PIKACHU, TRUE
        switch VAR_RESULT
        case 0, CeladonCity_Hotel_EventScript_CosplayNormal
        case 1, CeladonCity_Hotel_EventScript_CosplayRockStar
        case 2, CeladonCity_Hotel_EventScript_CosplayBelle
        case 3, CeladonCity_Hotel_EventScript_CosplayPopStar
        case 4, CeladonCity_Hotel_EventScript_CosplayPhD
        case 5, CeladonCity_Hotel_EventScript_CosplayLibre
        goto CeladonCity_Hotel_EventScript_CosplayEnd

CeladonCity_Hotel_EventScript_CosplayNormal::
        setvar VAR_0x8004, SPECIES_PIKACHU_COSPLAY
        goto CeladonCity_Hotel_EventScript_ChangeCosplay

CeladonCity_Hotel_EventScript_CosplayRockStar::
        setvar VAR_0x8004, SPECIES_PIKACHU_ROCK_STAR
        goto CeladonCity_Hotel_EventScript_ChangeCosplay

CeladonCity_Hotel_EventScript_CosplayBelle::
        setvar VAR_0x8004, SPECIES_PIKACHU_BELLE
        goto CeladonCity_Hotel_EventScript_ChangeCosplay

CeladonCity_Hotel_EventScript_CosplayPopStar::
        setvar VAR_0x8004, SPECIES_PIKACHU_POP_STAR
        goto CeladonCity_Hotel_EventScript_ChangeCosplay

CeladonCity_Hotel_EventScript_CosplayPhD::
        setvar VAR_0x8004, SPECIES_PIKACHU_PHD
        goto CeladonCity_Hotel_EventScript_ChangeCosplay

CeladonCity_Hotel_EventScript_CosplayLibre::
        setvar VAR_0x8004, SPECIES_PIKACHU_LIBRE
        goto CeladonCity_Hotel_EventScript_ChangeCosplay

CeladonCity_Hotel_EventScript_ChangeCosplay::
        special Special_ChangeCosplayPikachuForm
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_Hotel_EventScript_NoCosplayPikachu
        msgbox CeladonCity_Hotel_Text_CosplayChanged, MSGBOX_DEFAULT
        goto CeladonCity_Hotel_EventScript_CosplayEnd

CeladonCity_Hotel_EventScript_NoCosplayPikachu::
        msgbox CeladonCity_Hotel_Text_NoCosplayPikachu, MSGBOX_DEFAULT

CeladonCity_Hotel_EventScript_CosplayEnd::
        release
        end

CeladonCity_Hotel_Text_ChooseCosplay::
        .string "Which costume should PIKACHU wear?$"

CeladonCity_Hotel_Text_CosplayChanged::
        .string "Perfect!\nPIKACHU has a brand-new look!$"

CeladonCity_Hotel_Text_NoCosplayPikachu::
        .string "You don't have a COSPLAY PIKACHU\nwith you.$"

CeladonCity_Hotel_EventScript_FurfrouStylist::
        lock
        faceplayer
        special Special_HasFurfrou
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_Hotel_EventScript_NoFurfrou
        msgbox CeladonCity_Hotel_Text_ChooseFurfrouStyle, MSGBOX_DEFAULT
        setvar VAR_0x8004, SCROLL_MULTI_FURFROU_STYLIST
        special ShowScrollableMultichoice
        switch VAR_RESULT
        case 0, CeladonCity_Hotel_EventScript_FurfrouNatural
        case 1, CeladonCity_Hotel_EventScript_FurfrouHeart
        case 2, CeladonCity_Hotel_EventScript_FurfrouStar
        case 3, CeladonCity_Hotel_EventScript_FurfrouDiamond
        case 4, CeladonCity_Hotel_EventScript_FurfrouDebutante
        case 5, CeladonCity_Hotel_EventScript_FurfrouMatron
        case 6, CeladonCity_Hotel_EventScript_FurfrouDandy
        case 7, CeladonCity_Hotel_EventScript_FurfrouLaReine
        case 8, CeladonCity_Hotel_EventScript_FurfrouKabuki
        case 9, CeladonCity_Hotel_EventScript_FurfrouPharaoh
        goto CeladonCity_Hotel_EventScript_FurfrouEnd

CeladonCity_Hotel_EventScript_FurfrouNatural::
        setvar VAR_0x8004, SPECIES_FURFROU_NATURAL
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_FurfrouHeart::
        setvar VAR_0x8004, SPECIES_FURFROU_HEART
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_FurfrouStar::
        setvar VAR_0x8004, SPECIES_FURFROU_STAR
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_FurfrouDiamond::
        setvar VAR_0x8004, SPECIES_FURFROU_DIAMOND
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_FurfrouDebutante::
        setvar VAR_0x8004, SPECIES_FURFROU_DEBUTANTE
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_FurfrouMatron::
        setvar VAR_0x8004, SPECIES_FURFROU_MATRON
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_FurfrouDandy::
        setvar VAR_0x8004, SPECIES_FURFROU_DANDY
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_FurfrouLaReine::
        setvar VAR_0x8004, SPECIES_FURFROU_LA_REINE
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_FurfrouKabuki::
        setvar VAR_0x8004, SPECIES_FURFROU_KABUKI
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_FurfrouPharaoh::
        setvar VAR_0x8004, SPECIES_FURFROU_PHARAOH
        goto CeladonCity_Hotel_EventScript_ChangeFurfrou

CeladonCity_Hotel_EventScript_ChangeFurfrou::
        special Special_ChangeFurfrouForm
        goto_if_eq VAR_RESULT, FALSE, CeladonCity_Hotel_EventScript_NoFurfrou
        msgbox CeladonCity_Hotel_Text_FurfrouChanged, MSGBOX_DEFAULT
        goto CeladonCity_Hotel_EventScript_FurfrouEnd

CeladonCity_Hotel_EventScript_NoFurfrou::
        msgbox CeladonCity_Hotel_Text_NoFurfrou, MSGBOX_DEFAULT

CeladonCity_Hotel_EventScript_FurfrouEnd::
        release
        end

CeladonCity_Hotel_Text_ChooseFurfrouStyle::
        .string "Which style should FURFROU have?$"

CeladonCity_Hotel_Text_FurfrouChanged::
        .string "There we are!\nFURFROU looks wonderful!$"

CeladonCity_Hotel_Text_NoFurfrou::
        .string "You'll need a FURFROU with you\nbefore I can style it.$"

