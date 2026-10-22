FrontCity_House2_Frlg_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, FrontCity_House2_FanClub_OnTransition
    map_script MAP_SCRIPT_ON_FRAME_TABLE, FrontCity_House2_FanClub_OnFrame
    .byte 0

FrontCity_House2_FanClub_OnTransition::
    special Script_TryLoseFansFromPlayTime
    setvar VAR_TEMP_1, 1
    goto_if_set FLAG_FRONT_CITY_FAN_CLUB_WELCOMED, FrontCity_House2_FanClub_TransitionDone
    goto_if_lt VAR_MAP_SCENE_SAFFRON_CITY_POKEMON_TRAINER_FAN_CLUB, 1, FrontCity_House2_FanClub_TransitionDone
    setvar VAR_TEMP_1, 0
FrontCity_House2_FanClub_TransitionDone::
    end

FrontCity_House2_FanClub_OnFrame::
    map_script_2 VAR_TEMP_1, 0, FrontCity_House2_FanClub_Welcome
    .2byte 0

FrontCity_House2_FanClub_Welcome::
    lockall
    textcolor NPC_TEXT_COLOR_FEMALE
    msgbox SaffronCity_PokemonTrainerFanClub_Text_YourePlayerWereYourFansNow
    setflag FLAG_FRONT_CITY_FAN_CLUB_WELCOMED
    setvar VAR_TEMP_1, 1
    releaseall
    end

FrontCity_House2_Frlg_EventScript_Sign::
    lockall
    msgbox FrontCity_House2_Frlg_Text_ProfileIntro, MSGBOX_DEFAULT
    setvar VAR_0x8004, 0
    special ShowEasyChatProfile
    waitmessage
    waitbuttonpress
    closemessage
    releaseall
    end

FrontCity_House2_Frlg_Text_ProfileIntro::
    .string "The KANTO CHAMPION and future\n"
    .string "GYM LEADER has this to say:$"

@ FRONT_CITY_FAN_DIALOGUES_V1

FrontCity_House2_FanClub_Member1::
    lock
    faceplayer
    setvar VAR_0x8004, FANCLUB_MEMBER1
    specialvar VAR_RESULT, Script_IsFanClubMemberFanOfPlayer
    goto_if_eq VAR_RESULT, TRUE, FrontCity_House2_FanClub_Member1_PlayerFan
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, (NUM_TRAINER_FAN_CLUB_MEMBERS - 1), FrontCity_House2_FanClub_Member1_OnlyOtherFan
    msgbox FrontCity_House2_FanClub_Member1_Text_Favorite, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member1_PlayerFan::
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, 1, FrontCity_House2_FanClub_Member1_OnlyPlayerFan
    msgbox FrontCity_House2_FanClub_Member1_Text_PlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member1_OnlyPlayerFan::
    msgbox FrontCity_House2_FanClub_Member1_Text_OnlyPlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member1_OnlyOtherFan::
    msgbox FrontCity_House2_FanClub_Member1_Text_OnlyOtherFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member1_Text_Favorite::
    .string "I'm a fan of BRAWLY!\n"
    .string "His fighting spirit is amazing.\p"
    .string "You'll have to impress me if you\n"
    .string "want me cheering for you!$"

FrontCity_House2_FanClub_Member1_Text_OnlyOtherFan::
    .string "Everyone here cheers for you,\n"
    .string "{PLAYER}.\p"
    .string "But I'm still BRAWLY's fan.\n"
    .string "You'll have to win me over!$"

FrontCity_House2_FanClub_Member1_Text_PlayerFan::
.string "I'll always be cheering for you!\p"
	.string "Go, {PLAYER}, go!$"

FrontCity_House2_FanClub_Member1_Text_OnlyPlayerFan::
.string "I'll always believe in you,\n"
	.string "{PLAYER}.\p"
	.string "Please show the others what you're\n"
	.string "like when you battle seriously.$"

FrontCity_House2_FanClub_Member4::
    lock
    faceplayer
    setvar VAR_0x8004, FANCLUB_MEMBER4
    specialvar VAR_RESULT, Script_IsFanClubMemberFanOfPlayer
    goto_if_eq VAR_RESULT, TRUE, FrontCity_House2_FanClub_Member4_PlayerFan
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, (NUM_TRAINER_FAN_CLUB_MEMBERS - 1), FrontCity_House2_FanClub_Member4_OnlyOtherFan
    msgbox FrontCity_House2_FanClub_Member4_Text_Favorite, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member4_PlayerFan::
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, 1, FrontCity_House2_FanClub_Member4_OnlyPlayerFan
    msgbox FrontCity_House2_FanClub_Member4_Text_PlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member4_OnlyPlayerFan::
    msgbox FrontCity_House2_FanClub_Member4_Text_OnlyPlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member4_OnlyOtherFan::
    msgbox FrontCity_House2_FanClub_Member4_Text_OnlyOtherFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member4_Text_Favorite::
    .string "NOLAND is my favorite TRAINER!\p"
    .string "He can make so many different\n"
    .string "POKEMON shine in battle.$"

FrontCity_House2_FanClub_Member4_Text_OnlyOtherFan::
    .string "Everyone here cheers for you,\n"
    .string "{PLAYER}.\p"
    .string "But I'm still NOLAND's fan.\n"
    .string "You'll have to win me over!$"

FrontCity_House2_FanClub_Member4_Text_PlayerFan::
.string "It's {PLAYER}!\n"
	.string "It's {PLAYER}!\p"
	.string "I want to be like {PLAYER} one day!$"

FrontCity_House2_FanClub_Member4_Text_OnlyPlayerFan::
.string "Everyone stopped being {PLAYER}'s\n"
	.string "fan…\p"
	.string "But that means I can have {PLAYER}\n"
	.string "all to myself!\p"
	.string "Yay! Go for it!\n"
	.string "My one and only {PLAYER}!$"

FrontCity_House2_FanClub_Member2::
    lock
    faceplayer
    setvar VAR_0x8004, FANCLUB_MEMBER2
    specialvar VAR_RESULT, Script_IsFanClubMemberFanOfPlayer
    goto_if_eq VAR_RESULT, TRUE, FrontCity_House2_FanClub_Member2_PlayerFan
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, (NUM_TRAINER_FAN_CLUB_MEMBERS - 1), FrontCity_House2_FanClub_Member2_OnlyOtherFan
    msgbox FrontCity_House2_FanClub_Member2_Text_Favorite, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member2_PlayerFan::
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, 1, FrontCity_House2_FanClub_Member2_OnlyPlayerFan
    msgbox FrontCity_House2_FanClub_Member2_Text_PlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member2_OnlyPlayerFan::
    msgbox FrontCity_House2_FanClub_Member2_Text_OnlyPlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member2_OnlyOtherFan::
    msgbox FrontCity_House2_FanClub_Member2_Text_OnlyOtherFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member2_Text_Favorite::
    .string "I cheer for GRETA!\n"
    .string "She never gives up in battle.\p"
    .string "That's the spirit I admire!$"

FrontCity_House2_FanClub_Member2_Text_OnlyOtherFan::
    .string "Everyone here cheers for you,\n"
    .string "{PLAYER}.\p"
    .string "But I'm still GRETA's fan.\n"
    .string "You'll have to win me over!$"

FrontCity_House2_FanClub_Member2_Text_PlayerFan::
.string "Oh! It's {PLAYER}!\n"
	.string "Too cool!\p"
	.string "Oh!\n"
	.string "Oh, yeah!\p"
	.string "Can you autograph something?\n"
	.string "How about my shorts?$"

FrontCity_House2_FanClub_Member2_Text_OnlyPlayerFan::
.string "However hot it's been…\p"
	.string "And however cold it may get…\p"
	.string "I've always believed in, and worn,\n"
	.string "shorts!\p"
	.string "I'm counting on you to keep\n"
	.string "winning!\p"
	.string "I believe in you just as much as\n"
	.string "I believe in shorts!$"

FrontCity_House2_FanClub_Member3::
    lock
    faceplayer
    setvar VAR_0x8004, FANCLUB_MEMBER3
    specialvar VAR_RESULT, Script_IsFanClubMemberFanOfPlayer
    goto_if_eq VAR_RESULT, TRUE, FrontCity_House2_FanClub_Member3_PlayerFan
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, (NUM_TRAINER_FAN_CLUB_MEMBERS - 1), FrontCity_House2_FanClub_Member3_OnlyOtherFan
    msgbox FrontCity_House2_FanClub_Member3_Text_Favorite, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member3_PlayerFan::
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, 1, FrontCity_House2_FanClub_Member3_OnlyPlayerFan
    msgbox FrontCity_House2_FanClub_Member3_Text_PlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member3_OnlyPlayerFan::
    msgbox FrontCity_House2_FanClub_Member3_Text_OnlyPlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member3_OnlyOtherFan::
    msgbox FrontCity_House2_FanClub_Member3_Text_OnlyOtherFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member3_Text_Favorite::
    .string "TUCKER turns every battle\n"
    .string "into a spectacular show.\p"
    .string "That's why I'm his fan!$"

FrontCity_House2_FanClub_Member3_Text_OnlyOtherFan::
    .string "Everyone here cheers for you,\n"
    .string "{PLAYER}.\p"
    .string "But I'm still TUCKER's fan.\n"
    .string "You'll have to win me over!$"

FrontCity_House2_FanClub_Member3_Text_PlayerFan::
.string "{PLAYER}, I've had the pleasure of\n"
	.string "watching you battle.\p"
	.string "It brings back sweet memories of\n"
	.string "my own long-lost youth.\p"
	.string "May you continue to find success.\n"
	.string "You have a fan in me!$"

FrontCity_House2_FanClub_Member3_Text_OnlyPlayerFan::
.string "I have journeyed far and wide\n"
	.string "across the lands.\p"
	.string "But never have I seen a TRAINER\n"
	.string "of your magnificence.\p"
	.string "Take courage in your abilities\n"
	.string "and keep battling on!\p"
	.string "Make that a promise to me,\n"
	.string "my young idol!$"

FrontCity_House2_FanClub_Member6::
    lock
    faceplayer
    setvar VAR_0x8004, FANCLUB_MEMBER6
    specialvar VAR_RESULT, Script_IsFanClubMemberFanOfPlayer
    goto_if_eq VAR_RESULT, TRUE, FrontCity_House2_FanClub_Member6_PlayerFan
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, (NUM_TRAINER_FAN_CLUB_MEMBERS - 1), FrontCity_House2_FanClub_Member6_OnlyOtherFan
    msgbox FrontCity_House2_FanClub_Member6_Text_Favorite, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member6_PlayerFan::
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, 1, FrontCity_House2_FanClub_Member6_OnlyPlayerFan
    msgbox FrontCity_House2_FanClub_Member6_Text_PlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member6_OnlyPlayerFan::
    msgbox FrontCity_House2_FanClub_Member6_Text_OnlyPlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member6_OnlyOtherFan::
    msgbox FrontCity_House2_FanClub_Member6_Text_OnlyOtherFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member6_Text_Favorite::
    .string "LUCY stays so calm in battle.\p"
    .string "That's the kind of confidence\n"
    .string "I wish I had!$"

FrontCity_House2_FanClub_Member6_Text_OnlyOtherFan::
    .string "Everyone here cheers for you,\n"
    .string "{PLAYER}.\p"
    .string "But I'm still LUCY's fan.\n"
    .string "You'll have to win me over!$"

FrontCity_House2_FanClub_Member6_Text_PlayerFan::
.string "Oh, my goodness!\n"
	.string "Is it really you, {PLAYER}?\p"
	.string "I have to tell you, I adore the\n"
	.string "way you battle.\p"
	.string "I hope you'll keep at it.\n"
	.string "I'll be your number one fan!$"

FrontCity_House2_FanClub_Member6_Text_OnlyPlayerFan::
.string "Oh, my goodness!\n"
	.string "If it isn't {PLAYER}!\p"
	.string "It's so disappointing… I realized\n"
	.string "I'm your number-one-and-only fan!\p"
	.string "Well, it can't be helped!\n"
	.string "Let me cheer you on, at least!\p"
	.string "Hurray, hurray, {PLAYER}!$"

FrontCity_House2_FanClub_Member5::
    lock
    faceplayer
    setvar VAR_0x8004, FANCLUB_MEMBER5
    specialvar VAR_RESULT, Script_IsFanClubMemberFanOfPlayer
    goto_if_eq VAR_RESULT, TRUE, FrontCity_House2_FanClub_Member5_PlayerFan
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, (NUM_TRAINER_FAN_CLUB_MEMBERS - 1), FrontCity_House2_FanClub_Member5_OnlyOtherFan
    msgbox FrontCity_House2_FanClub_Member5_Text_Favorite, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member5_PlayerFan::
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, 1, FrontCity_House2_FanClub_Member5_OnlyPlayerFan
    msgbox FrontCity_House2_FanClub_Member5_Text_PlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member5_OnlyPlayerFan::
    msgbox FrontCity_House2_FanClub_Member5_Text_OnlyPlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member5_OnlyOtherFan::
    msgbox FrontCity_House2_FanClub_Member5_Text_OnlyOtherFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member5_Text_Favorite::
    .string "I admire SPENSER.\p"
    .string "The bond he shares with his\n"
    .string "POKEMON is something special.$"

FrontCity_House2_FanClub_Member5_Text_OnlyOtherFan::
    .string "Everyone here cheers for you,\n"
    .string "{PLAYER}.\p"
    .string "But I'm still SPENSER's fan.\n"
    .string "You'll have to win me over!$"

FrontCity_House2_FanClub_Member5_Text_PlayerFan::
.string "Oh, man, oh, man!\n"
	.string "Cool! Too cool!\p"
	.string "…Huh?\n"
	.string "No, not you.\p"
	.string "Just the way you battle.\n"
	.string "That's cool.$"

FrontCity_House2_FanClub_Member5_Text_OnlyPlayerFan::
.string "Yo, {PLAYER}!\p"
	.string "Looks like I'm the only one left\n"
	.string "out of your fans.\p"
	.string "But, you know, I like being an only\n"
	.string "fan… It's less stressful.\p"
	.string "Keep up and at it!$"

FrontCity_House2_FanClub_Member7::
    lock
    faceplayer
    setvar VAR_0x8004, FANCLUB_MEMBER7
    specialvar VAR_RESULT, Script_IsFanClubMemberFanOfPlayer
    goto_if_eq VAR_RESULT, TRUE, FrontCity_House2_FanClub_Member7_PlayerFan
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, (NUM_TRAINER_FAN_CLUB_MEMBERS - 1), FrontCity_House2_FanClub_Member7_OnlyOtherFan
    msgbox FrontCity_House2_FanClub_Member7_Text_Favorite, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member7_PlayerFan::
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, 1, FrontCity_House2_FanClub_Member7_OnlyPlayerFan
    msgbox FrontCity_House2_FanClub_Member7_Text_PlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member7_OnlyPlayerFan::
    msgbox FrontCity_House2_FanClub_Member7_Text_OnlyPlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member7_OnlyOtherFan::
    msgbox FrontCity_House2_FanClub_Member7_Text_OnlyOtherFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member7_Text_Favorite::
    .string "BRANDON never backs down from\n"
    .string "a challenge.\p"
    .string "That's a TRAINER worth cheering!$"

FrontCity_House2_FanClub_Member7_Text_OnlyOtherFan::
    .string "Everyone here cheers for you,\n"
    .string "{PLAYER}.\p"
    .string "But I'm still BRANDON's fan.\n"
    .string "You'll have to win me over!$"

FrontCity_House2_FanClub_Member7_Text_PlayerFan::
.string "Amazing!\n"
	.string "{PLAYER}, you really are amazing!\p"
	.string "Instead of just watching, maybe\n"
	.string "I should become a TRAINER, too.$"

FrontCity_House2_FanClub_Member7_Text_OnlyPlayerFan::
.string "I'm your only fan…\n"
	.string "Sigh… This is lonely…\p"
	.string "Can't you try harder and make the\n"
	.string "others take notice of you?$"

FrontCity_House2_FanClub_Member8::
    lock
    faceplayer
    setvar VAR_0x8004, FANCLUB_MEMBER8
    specialvar VAR_RESULT, Script_IsFanClubMemberFanOfPlayer
    goto_if_eq VAR_RESULT, TRUE, FrontCity_House2_FanClub_Member8_PlayerFan
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, (NUM_TRAINER_FAN_CLUB_MEMBERS - 1), FrontCity_House2_FanClub_Member8_OnlyOtherFan
    msgbox FrontCity_House2_FanClub_Member8_Text_Favorite, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member8_PlayerFan::
    specialvar VAR_RESULT, Script_GetNumFansOfPlayerInTrainerFanClub
    goto_if_eq VAR_RESULT, 1, FrontCity_House2_FanClub_Member8_OnlyPlayerFan
    msgbox FrontCity_House2_FanClub_Member8_Text_PlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member8_OnlyPlayerFan::
    msgbox FrontCity_House2_FanClub_Member8_Text_OnlyPlayerFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member8_OnlyOtherFan::
    msgbox FrontCity_House2_FanClub_Member8_Text_OnlyOtherFan, MSGBOX_DEFAULT
    release
    end

FrontCity_House2_FanClub_Member8_Text_Favorite::
    .string "ANABEL seems to understand her\n"
    .string "POKEMON without saying a word.\p"
    .string "Watching her battle is amazing!$"

FrontCity_House2_FanClub_Member8_Text_OnlyOtherFan::
    .string "Everyone here cheers for you,\n"
    .string "{PLAYER}.\p"
    .string "But I'm still ANABEL's fan.\n"
    .string "You'll have to win me over!$"

FrontCity_House2_FanClub_Member8_Text_PlayerFan::
.string "Hiyah!\p"
	.string "Your battling style is most\n"
	.string "educational.\p"
	.string "I hope that you will keep plugging\n"
	.string "away at success, hiyah!$"

FrontCity_House2_FanClub_Member8_Text_OnlyPlayerFan::
.string "Instead of just watching others\n"
	.string "battle, battle yourself!\p"
	.string "…My DOJO's MASTER chewed me out\n"
	.string "like that…\p"
	.string "But I won't let that stop me from\n"
	.string "being your fan!\p"
	.string "I can't stop being your fan!$"
