CeladonCity_DepartmentStore_3F_Frlg_MapScripts::
	.byte 0

CeladonCity_DepartmentStore_3F_EventScript_CounterTutor::
	lock
	faceplayer
	showmoneybox 0, 0
	msgbox CeladonCity_DepartmentStore_3F_Text_LuxuryBallService, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CeladonCity_DepartmentStore_3F_EventScript_LuxuryDecline
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_DepartmentStore_3F_EventScript_LuxuryNoMoney
	hidemoneybox
	msgbox CeladonCity_DepartmentStore_3F_Text_ChooseLuxuryMon
	special ChoosePartyMon
	lock
	faceplayer
	goto_if_ge VAR_0x8004, PARTY_SIZE, CeladonCity_DepartmentStore_3F_EventScript_LuxuryCancel
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, CeladonCity_DepartmentStore_3F_EventScript_LuxuryEgg
	specialvar VAR_RESULT, GetSelectedMonPokeBall
	goto_if_eq VAR_RESULT, BALL_LUXURY, CeladonCity_DepartmentStore_3F_EventScript_AlreadyLuxury
	showmoneybox 0, 0
	removemoney 10000
	updatemoneybox
	playse SE_SHOP
	special SetSelectedMonLuxuryBall
	special BufferMonNickname
	msgbox CeladonCity_DepartmentStore_3F_Text_LuxuryComplete
	hidemoneybox
	release
	end

CeladonCity_DepartmentStore_3F_EventScript_LuxuryNoMoney::
	msgbox CeladonCity_DepartmentStore_3F_Text_LuxuryNoMoney
	hidemoneybox
	release
	end

CeladonCity_DepartmentStore_3F_EventScript_LuxuryDecline::
	msgbox CeladonCity_DepartmentStore_3F_Text_LuxuryDecline
	hidemoneybox
	release
	end

CeladonCity_DepartmentStore_3F_EventScript_LuxuryCancel::
	release
	end

CeladonCity_DepartmentStore_3F_EventScript_LuxuryEgg::
	msgbox CeladonCity_DepartmentStore_3F_Text_LuxuryEgg
	release
	end

CeladonCity_DepartmentStore_3F_EventScript_AlreadyLuxury::
	msgbox CeladonCity_DepartmentStore_3F_Text_AlreadyLuxury
	release
	end

CeladonCity_DepartmentStore_3F_Text_LuxuryBallService::
	.string "Welcome to our LUXURY BALL\n"
	.string "conversion service!\p"
	.string "For 10,000, I can replace a\n"
	.string "POKéMON's current BALL.\p"
	.string "Would you like the service?$"

CeladonCity_DepartmentStore_3F_Text_ChooseLuxuryMon::
	.string "Which POKéMON should receive our\n"
	.string "luxury treatment?$"

CeladonCity_DepartmentStore_3F_Text_LuxuryComplete::
	.string "{STR_VAR_1} was transferred into\n"
	.string "a beautiful LUXURY BALL!$"

CeladonCity_DepartmentStore_3F_Text_LuxuryNoMoney::
	.string "You don't have enough money\n"
	.string "for the service.$"

CeladonCity_DepartmentStore_3F_Text_LuxuryDecline::
	.string "Of course. Luxury should never\n"
	.string "be rushed.$"

CeladonCity_DepartmentStore_3F_Text_LuxuryEgg::
	.string "An EGG can't undergo a BALL\n"
	.string "conversion.$"

CeladonCity_DepartmentStore_3F_Text_AlreadyLuxury::
	.string "That POKéMON already resides in\n"
	.string "a LUXURY BALL.$"

CeladonCity_DepartmentStore_3F_EventScript_GBAKid1::
	msgbox CeladonCity_DepartmentStore_3F_Text_OTStandsForOriginalTrainer, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_GBAKid2::
	msgbox CeladonCity_DepartmentStore_3F_Text_BuddyTradingKangaskhanForHaunter, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_GBAKid3::
	msgbox CeladonCity_DepartmentStore_3F_Text_HaunterEvolvedOnTrade, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_LittleGirl::
	msgbox CeladonCity_DepartmentStore_3F_Text_CanIdentifyTradeMonsByID, MSGBOX_NPC
	end

CeladonCity_DepartmentStore_3F_EventScript_SuperNES::
	msgbox CeladonCity_DepartmentStore_3F_Text_ItsSuperNES, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV1::
	msgbox CeladonCity_DepartmentStore_3F_Text_AnRPG, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV2::
	msgbox CeladonCity_DepartmentStore_3F_Text_SportsGame, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV3::
	msgbox CeladonCity_DepartmentStore_3F_Text_PuzzleGame, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_TV4::
	msgbox CeladonCity_DepartmentStore_3F_Text_FightingGame, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_FloorSign::
	msgbox CeladonCity_DepartmentStore_3F_Text_TVGameShop, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_EventScript_Poster::
	msgbox CeladonCity_DepartmentStore_3F_Text_RedGreenBothArePokemon, MSGBOX_SIGN
	end

CeladonCity_DepartmentStore_3F_Text_OTStandsForOriginalTrainer::
	.string "Captured POKéMON are registered\n"
	.string "with an ID No. and the OT.\p"
	.string "OT stands for “Original TRAINER” -\n"
	.string "the TRAINER that caught it first.$"

CeladonCity_DepartmentStore_3F_Text_BuddyTradingKangaskhanForHaunter::
	.string "All right!\p"
	.string "My buddy's going to trade me his\n"
	.string "KANGASKHAN for my HAUNTER!$"

CeladonCity_DepartmentStore_3F_Text_HaunterEvolvedOnTrade::
	.string "Come on, HAUNTER!\p"
	.string "I love HAUNTER!\n"
	.string "I collect them!\p"
	.string "Huh?\p"
	.string "HAUNTER turned into a different\n"
	.string "POKéMON while being traded!$"

CeladonCity_DepartmentStore_3F_Text_CanIdentifyTradeMonsByID::
	.string "You can identify POKéMON you get\n"
	.string "in trades by their ID Numbers.$"

CeladonCity_DepartmentStore_3F_Text_ItsSuperNES::
	.string "It's a Super NES.$"

CeladonCity_DepartmentStore_3F_Text_AnRPG::
	.string "An RPG!\n"
	.string "There's no time for that!$"

CeladonCity_DepartmentStore_3F_Text_SportsGame::
	.string "A sports game!\n"
	.string "Dad'll like that!$"

CeladonCity_DepartmentStore_3F_Text_PuzzleGame::
	.string "A puzzle game!\n"
	.string "Looks addictive!$"

CeladonCity_DepartmentStore_3F_Text_FightingGame::
	.string "A fighting game!\n"
	.string "Looks tough!$"

CeladonCity_DepartmentStore_3F_Text_TVGameShop::
	.string "3F: TV GAME SHOP$"

CeladonCity_DepartmentStore_3F_Text_RedGreenBothArePokemon::
	.string "Red and Green!\n"
	.string "Both are POKéMON!$"

Text_CounterTeach::
	.string "Oh, hi!\n"
	.string "I finally finished POKéMON.\p"
	.string "Not done yet? How about I teach\n"
	.string "you a good move?\p"
	.string "The move I have in mind is\n"
	.string "COUNTER.\p"
	.string "Not like the one I'm leaning on,\n"
	.string "mind you!$"

Text_CounterDeclined::
	.string "You're not interested? Come see\n"
	.string "me if you change your mind.$"

Text_CounterWhichMon::
	.string "Which POKéMON should I teach\n"
	.string "COUNTER to?$"

Text_CounterTaught::
	.string "Are you using that COUNTER move\n"
	.string "I taught your POKéMON?$"
