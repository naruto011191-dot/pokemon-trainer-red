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
