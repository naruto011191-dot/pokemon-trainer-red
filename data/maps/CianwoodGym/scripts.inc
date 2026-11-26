@ Johto V4: CianwoodGym, geografia; nessuna storia o NPC
CianwoodGym_MapScripts::
    .byte 0

CianwoodGym_EventScript_Chuck::
    lock
    faceplayer
    goto_if_defeated TRAINER_JOHTO_LEADER_CHUCK, CianwoodGym_EventScript_Chuck_Defeated
    msgbox CianwoodGym_EventScript_Chuck_Challenge, MSGBOX_DEFAULT
    closemessage
    trainerbattle_no_intro TRAINER_JOHTO_LEADER_CHUCK, CianwoodGym_EventScript_Chuck_BattleEnd
    goto_if_defeated TRAINER_JOHTO_LEADER_CHUCK, CianwoodGym_EventScript_Chuck_Defeated
    release
    end

CianwoodGym_EventScript_Chuck_Defeated::
    goto_if_set FLAG_GOT_JOHTO_CHUCK_RARE_CANDY, CianwoodGym_EventScript_Chuck_PostReward
    giveitem ITEM_RARE_CANDY
    goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
    setflag FLAG_GOT_JOHTO_CHUCK_RARE_CANDY

CianwoodGym_EventScript_Chuck_PostReward:
    msgbox CianwoodGym_EventScript_Chuck_After, MSGBOX_DEFAULT
    release
    end

CianwoodGym_EventScript_Chuck_Challenge:
    .string "I'm CHUCK, the GYM LEADER.\p"
    .string "My team is ready. Let's battle!$"

CianwoodGym_EventScript_Chuck_BattleEnd:
    .string "That was a fine battle!$"

CianwoodGym_EventScript_Chuck_After:
    .string "Well battled, {PLAYER}!\p"
    .string "My favorite move is FOCUS PUNCH.\n"
    .string "It takes patience and good timing.$"

CianwoodGym_EventScript_Nob::
	trainerbattle_single TRAINER_CIANWOOD_GYM_NOB, CianwoodGym_Text_NobSeen, CianwoodGym_Text_NobBeaten
	msgbox CianwoodGym_Text_NobAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_Text_NobSeen:
	.string "Let your POKéMON do the talking.\nShow me what they can do!$"

CianwoodGym_Text_NobBeaten:
	.string "I'm speechless!$"

CianwoodGym_Text_NobAfter:
	.string "You made your point out there.$"

CianwoodGym_EventScript_Yoshi::
	trainerbattle_single TRAINER_CIANWOOD_GYM_YOSHI, CianwoodGym_Text_YoshiSeen, CianwoodGym_Text_YoshiBeaten
	msgbox CianwoodGym_Text_YoshiAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_Text_YoshiSeen:
	.string "My POKéMON and I trust each other.\nCan you match that?$"

CianwoodGym_Text_YoshiBeaten:
	.string "That was a tough fight!$"

CianwoodGym_Text_YoshiAfter:
	.string "You have a strong bond with\nyour POKéMON, too.$"

CianwoodGym_EventScript_Lao::
	trainerbattle_single TRAINER_CIANWOOD_GYM_LAO, CianwoodGym_Text_LaoSeen, CianwoodGym_Text_LaoBeaten
	msgbox CianwoodGym_Text_LaoAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_Text_LaoSeen:
	.string "A martial artist faces any\nchallenge. Come on!$"

CianwoodGym_Text_LaoBeaten:
	.string "You caught me off guard!$"

CianwoodGym_Text_LaoAfter:
	.string "A good PSYCHIC move can stop a\nFIGHTING POKéMON in its tracks.$"

CianwoodGym_EventScript_Lung::
	trainerbattle_single TRAINER_CIANWOOD_GYM_LUNG, CianwoodGym_Text_LungSeen, CianwoodGym_Text_LungBeaten
	msgbox CianwoodGym_Text_LungAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_Text_LungSeen:
	.string "My team has been training hard.\nReady for a fight?$"

CianwoodGym_Text_LungBeaten:
	.string "You broke through my guard!$"

CianwoodGym_Text_LungAfter:
	.string "Looks like I still have a lot\nto learn from CHUCK.$"
