PartyPhoto_EventScript_Photographer::
    lockall
    faceplayer
    msgbox PartyPhoto_Text_Offer, MSGBOX_YESNO
    goto_if_eq VAR_RESULT, NO, PartyPhoto_EventScript_Decline
    msgbox PartyPhoto_Text_GetReady, MSGBOX_DEFAULT
    closemessage
    fadescreenswapbuffers FADE_TO_BLACK
    special ShowPartyPhotoLineup
    goto_if_eq VAR_RESULT, 0, PartyPhoto_EventScript_Failed
    removeobject VAR_LAST_TALKED
    delay 30
    fadescreenswapbuffers FADE_FROM_BLACK
    special PartyPhoto_WaitForA
    waitstate
    fadescreenswapbuffers FADE_TO_BLACK
    special HidePartyPhotoLineup
    addobject VAR_LAST_TALKED
    setvar VAR_0x8004, MON_ICON_TINT_NORMAL
    special UpdateTrainerCardPhotoIcons
    delay 20
    fadescreenswapbuffers FADE_FROM_BLACK
    msgbox PartyPhoto_Text_Done, MSGBOX_DEFAULT
    releaseall
    end

PartyPhoto_EventScript_Decline::
    msgbox PartyPhoto_Text_Decline, MSGBOX_DEFAULT
    releaseall
    end

PartyPhoto_EventScript_Failed::
    fadescreenswapbuffers FADE_FROM_BLACK
    msgbox PartyPhoto_Text_Failed, MSGBOX_DEFAULT
    releaseall
    end

PartyPhoto_Text_Offer::
    .string "I'm CAMERON, the photographer!\p"
    .string "Would you like a photo with\n"
    .string "your POKéMON?$"

PartyPhoto_Text_GetReady::
    .string "Let's get everyone in position!\p"
    .string "Take a screenshot if you like.\n"
    .string "Press A when you're finished.\p"
    .string "I'll also print your team\n"
    .string "on the back of your TRAINER CARD!$"

PartyPhoto_Text_Done::
    .string "All done! Your team's picture is\n"
    .string "on your TRAINER CARD!$"

PartyPhoto_Text_Decline::
    .string "Another time, then!$"

PartyPhoto_Text_Failed::
    .string "Sorry, I couldn't arrange the photo.\n"
    .string "Let's try again another time!$"
