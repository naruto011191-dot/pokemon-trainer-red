EcruteakCity_Theater_MapScripts::
	.byte 0

EcruteakCity_Theater_EventScript_KimonoChallenge::
	lockall
	goto_if_set FLAG_RECEIVED_ECRUTEAK_KIMONO_BLACK_BELT, EcruteakCity_Theater_EventScript_Completed
	goto_if_defeated TRAINER_ECRUTEAK_KIMONO_KUNI, EcruteakCity_Theater_EventScript_Reward
	msgbox EcruteakCity_Theater_Text_Challenge, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EcruteakCity_Theater_EventScript_Declined
	closemessage

EcruteakCity_Theater_EventScript_Zuki::
	goto_if_defeated TRAINER_ECRUTEAK_KIMONO_ZUKI, EcruteakCity_Theater_EventScript_Naoko
	setvar VAR_LAST_TALKED, LOCALID_ECRUTEAK_KIMONO_ZUKI
	msgbox EcruteakCity_Theater_Text_Zuki, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ECRUTEAK_KIMONO_ZUKI, EcruteakCity_Theater_Text_Beaten

EcruteakCity_Theater_EventScript_Naoko::
	goto_if_defeated TRAINER_ECRUTEAK_KIMONO_NAOKO, EcruteakCity_Theater_EventScript_Miki
	setvar VAR_LAST_TALKED, LOCALID_ECRUTEAK_KIMONO_NAOKO
	msgbox EcruteakCity_Theater_Text_Naoko, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ECRUTEAK_KIMONO_NAOKO, EcruteakCity_Theater_Text_Beaten

EcruteakCity_Theater_EventScript_Miki::
	goto_if_defeated TRAINER_ECRUTEAK_KIMONO_MIKI, EcruteakCity_Theater_EventScript_Sayo
	setvar VAR_LAST_TALKED, LOCALID_ECRUTEAK_KIMONO_MIKI
	msgbox EcruteakCity_Theater_Text_Miki, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ECRUTEAK_KIMONO_MIKI, EcruteakCity_Theater_Text_Beaten

EcruteakCity_Theater_EventScript_Sayo::
	goto_if_defeated TRAINER_ECRUTEAK_KIMONO_SAYO, EcruteakCity_Theater_EventScript_Kuni
	setvar VAR_LAST_TALKED, LOCALID_ECRUTEAK_KIMONO_SAYO
	msgbox EcruteakCity_Theater_Text_Sayo, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ECRUTEAK_KIMONO_SAYO, EcruteakCity_Theater_Text_Beaten

EcruteakCity_Theater_EventScript_Kuni::
	goto_if_defeated TRAINER_ECRUTEAK_KIMONO_KUNI, EcruteakCity_Theater_EventScript_Reward
	setvar VAR_LAST_TALKED, LOCALID_ECRUTEAK_KIMONO_KUNI
	msgbox EcruteakCity_Theater_Text_Kuni, MSGBOX_DEFAULT
	closemessage
	trainerbattle_no_intro TRAINER_ECRUTEAK_KIMONO_KUNI, EcruteakCity_Theater_Text_Beaten

EcruteakCity_Theater_EventScript_Reward::
	msgbox EcruteakCity_Theater_Text_Reward, MSGBOX_DEFAULT
	giveitem ITEM_BLACK_BELT
	goto_if_eq VAR_RESULT, FALSE, EcruteakCity_Theater_EventScript_BagFull
	setflag FLAG_RECEIVED_ECRUTEAK_KIMONO_BLACK_BELT
	goto EcruteakCity_Theater_EventScript_End

EcruteakCity_Theater_EventScript_BagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	goto EcruteakCity_Theater_EventScript_End

EcruteakCity_Theater_EventScript_Completed::
	msgbox EcruteakCity_Theater_Text_Completed, MSGBOX_DEFAULT
	goto EcruteakCity_Theater_EventScript_End

EcruteakCity_Theater_EventScript_Declined::
	msgbox EcruteakCity_Theater_Text_Declined, MSGBOX_DEFAULT
EcruteakCity_Theater_EventScript_End::
	closemessage
	releaseall
	end

EcruteakCity_Theater_Text_Challenge:
	.string "Welcome to the DANCE THEATER.\p"
	.string "Will you take on the five KIMONO\n"
	.string "GIRLS in a row?$"

EcruteakCity_Theater_Text_Declined:
	.string "We'll be here when you're ready.$"

EcruteakCity_Theater_Text_Reward:
	.string "You've defeated all five of us.\p"
	.string "Please accept this BLACK BELT.$"

EcruteakCity_Theater_Text_Completed:
	.string "Thank you for battling us.$"

EcruteakCity_Theater_Text_Beaten:
	.string "Well battled.$"

EcruteakCity_Theater_Text_Zuki:
	.string "I am ZUKI. Let us battle.$"

EcruteakCity_Theater_Text_Naoko:
	.string "I am NAOKO. Let us battle.$"

EcruteakCity_Theater_Text_Miki:
	.string "I am MIKI. Let us battle.$"

EcruteakCity_Theater_Text_Sayo:
	.string "I am SAYO. Let us battle.$"

EcruteakCity_Theater_Text_Kuni:
	.string "I am KUNI. Let us battle.$"
