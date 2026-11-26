@ Johto V4: GoldenrodCity_Gym, geografia; nessuna storia o NPC
GoldenrodCity_Gym_MapScripts::
    .byte 0

GoldenrodCity_Gym_EventScript_Whitney::
    lock
    faceplayer
    goto_if_defeated TRAINER_JOHTO_LEADER_WHITNEY, GoldenrodCity_Gym_EventScript_Whitney_Defeated
    msgbox GoldenrodCity_Gym_EventScript_Whitney_Challenge, MSGBOX_DEFAULT
    closemessage
    trainerbattle_no_intro TRAINER_JOHTO_LEADER_WHITNEY, GoldenrodCity_Gym_EventScript_Whitney_BattleEnd
    goto_if_defeated TRAINER_JOHTO_LEADER_WHITNEY, GoldenrodCity_Gym_EventScript_Whitney_Defeated
    release
    end

GoldenrodCity_Gym_EventScript_Whitney_Defeated::
    goto_if_set FLAG_GOT_JOHTO_WHITNEY_RARE_CANDY, GoldenrodCity_Gym_EventScript_Whitney_PostReward
    giveitem ITEM_RARE_CANDY
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_GOT_JOHTO_WHITNEY_RARE_CANDY

GoldenrodCity_Gym_EventScript_Whitney_PostReward:
    msgbox GoldenrodCity_Gym_EventScript_Whitney_After, MSGBOX_DEFAULT
    release
    end

GoldenrodCity_Gym_EventScript_Whitney_Challenge:
    .string "I'm WHITNEY, the GYM LEADER.\p"
    .string "My team is ready. Let's battle!$"

GoldenrodCity_Gym_EventScript_Whitney_BattleEnd:
    .string "That was a fine battle!$"

GoldenrodCity_Gym_EventScript_Whitney_After:
    .string "Well battled, {PLAYER}!\p"
    .string "My favorite move is ATTRACT.\n"
    .string "A little charm goes a long way!$"

GoldenrodCity_Gym_EventScript_Bridget::
	trainerbattle_single TRAINER_GOLDENROD_GYM_BRIDGET, GoldenrodCity_Gym_Text_LassBridgetSeen, GoldenrodCity_Gym_Text_LassBridgetBeaten
	msgbox GoldenrodCity_Gym_Text_LassBridgetAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_Gym_Text_LassBridgetSeen:
    .string "I like cute POKéMON better than\n"
    .string "strong POKéMON.\p"
    .string "But I have strong and cute POKéMON!$"

GoldenrodCity_Gym_Text_LassBridgetBeaten:
    .string "Oh, no, no, no!$"

GoldenrodCity_Gym_Text_LassBridgetAfter:
    .string "I'm trying to beat WHITNEY, but…\n"
    .string "It's depressing.\p"
    .string "I'm okay! If I lose, I'll just try\n"
    .string "harder next time!$"

GoldenrodCity_Gym_EventScript_Victoria::
	trainerbattle_single TRAINER_GOLDENROD_GYM_VICTORIA, GoldenrodCity_Gym_Text_BeautyVictoriaSeen, GoldenrodCity_Gym_Text_BeautyVictoriaBeaten
	msgbox GoldenrodCity_Gym_Text_BeautyVictoriaAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_Gym_Text_BeautyVictoriaSeen:
    .string "Oh, you are a cute little trainer!\p"
    .string "I like you, but I won't hold back!$"

GoldenrodCity_Gym_Text_BeautyVictoriaBeaten:
    .string "Let's see… Oops, it's over?$"

GoldenrodCity_Gym_Text_BeautyVictoriaAfter:
    .string "Wow, you must be good to beat me!\n"
    .string "Keep it up!$"

GoldenrodCity_Gym_EventScript_Samantha::
	trainerbattle_single TRAINER_GOLDENROD_GYM_SAMANTHA, GoldenrodCity_Gym_Text_BeautySamanthaSeen, GoldenrodCity_Gym_Text_BeautySamanthaBeaten
	msgbox GoldenrodCity_Gym_Text_BeautySamanthaAfter, MSGBOX_AUTOCLOSE
	end

GoldenrodCity_Gym_Text_BeautySamanthaSeen:
    .string "Give it your best shot, or I'll take\n"
    .string "you down!$"

GoldenrodCity_Gym_Text_BeautySamanthaBeaten:
    .string "No! Oh, PERSIAN, I'm so sorry!$"

GoldenrodCity_Gym_Text_BeautySamanthaAfter:
    .string "I taught PERSIAN moves for taking on\n"
    .string "any type…$"
