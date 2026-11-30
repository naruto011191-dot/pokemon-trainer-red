@ Informational signs and inscriptions from the Johto map layouts.

JohtoSign_AzaleaTown_Text_GymSign::
	.string "AZALEA TOWN\n"
	.string "POKéMON GYM\p"
	.string "LEADER: BUGSY\p"
	.string "The Walking Bug POKéMON\n"
	.string "Encyclopedia$"

JohtoSign_AzaleaTown_EventScript_GymSign::
	lock
	msgbox JohtoSign_AzaleaTown_Text_GymSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_AzaleaTown_Text_KurtsHouseSign::
	.string "KURT'S HOUSE$"

JohtoSign_AzaleaTown_EventScript_KurtSign::
	lock
	msgbox JohtoSign_AzaleaTown_Text_KurtsHouseSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_AzaleaTown_Text_IlexForestSign::
	.string "ILEX FOREST\p"
	.string "Enter through the gate.$"

JohtoSign_AzaleaTown_EventScript_IlexSign::
	lock
	msgbox JohtoSign_AzaleaTown_Text_IlexForestSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_AzaleaTown_Text_CharcoalKilnSign::
	.string "CHARCOAL KILN$"

JohtoSign_AzaleaTown_EventScript_KilnSign::
	lock
	msgbox JohtoSign_AzaleaTown_Text_CharcoalKilnSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_AzaleaTown_Text_SlowpokeWellSign::
	.string "SLOWPOKE WELL\p"
	.string "Also known as the RAINMAKER WELL.\p"
	.string "Locals believe that a SLOWPOKE's\n"
	.string "yawn summons rain.\p"
	.string "Records show that a SLOWPOKE's\n"
	.string "yawn ended a drought 400 years ago.$"

JohtoSign_AzaleaTown_EventScript_WellSign::
	lock
	msgbox JohtoSign_AzaleaTown_Text_SlowpokeWellSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_AzaleaTown_Text_Sign::
	.string "AZALEA TOWN\n"
	.string "Where People and POKéMON Live in\l"
	.string "Happy Harmony.$"

JohtoSign_AzaleaTown_EventScript_AzaleaSign::
	lock
	msgbox JohtoSign_AzaleaTown_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_AzaleaTown_Gym_Text_GymStatueCertified::
	.string "AZALEA TOWN POKéMON GYM\p"
	.string "BUGSY'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

JohtoSign_AzaleaTown_Gym_EventScript_Statue2::
	msgbox JohtoSign_AzaleaTown_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_AzaleaTown_Gym_Text_GymStatue::
	.string "AZALEA POKéMON GYM$"

JohtoSign_AzaleaTown_Gym_EventScript_Statue::
	lock
	goto_if_defeated TRAINER_JOHTO_LEADER_BUGSY, JohtoSign_AzaleaTown_Gym_EventScript_Statue2
	msgbox JohtoSign_AzaleaTown_Gym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_KurtsHouse_Text_CelebiStatue::
	.string "It's a statue of the forest's\n"
	.string "protector.$"

JohtoSign_AzaleaTown_KurtsHouse_EventScript_CelebiStatue::
	msgbox JohtoSign_KurtsHouse_Text_CelebiStatue, MSGBOX_SIGN
	closemessage
	end

JohtoSign_KurtsHouse_Text_OakPhoto::
	.string "…A young PROF. OAK?$"

JohtoSign_AzaleaTown_KurtsHouse_EventScript_OakPhoto::
	msgbox JohtoSign_KurtsHouse_Text_OakPhoto, MSGBOX_SIGN
	closemessage
	end

JohtoSign_BlackthornCity_Text_DragonDenSign::
	.string "DRAGON'S DEN AHEAD$"

JohtoSign_BlackthornCity_EventScript_DragonsDenSign::
	msgbox JohtoSign_BlackthornCity_Text_DragonDenSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_BlackthornGymSignText::
	.string "BLACKTHORN CITY POKéMON GYM\n"
	.string "LEADER: CLAIR\p"
	.string "The Blessed User of Dragon POKéMON$"

JohtoSign_BlackthornCity_EventScript_GymSign::
	msgbox JohtoSign_BlackthornGymSignText, MSGBOX_SIGN
	closemessage
	end

JohtoSign_BlackthornCity_Text_MoveDeletersHouseSign::
	.string "MOVE BROS' HOUSE$"

JohtoSign_BlackthornCity_EventScript_MoveHouseSign::
	msgbox JohtoSign_BlackthornCity_Text_MoveDeletersHouseSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_BlackthornCitySignText::
	.string "BLACKTHORN CITY\p"
	.string "A Quiet Mountain Retreat$"

JohtoSign_BlackthornCity_EventScript_CitySign::
	msgbox JohtoSign_BlackthornCitySignText, MSGBOX_SIGN
	closemessage
	end

JohtoSign_BlackthornGym_Text_GymStatueCertified::
	.string "BLACKTHORN CITY POKéMON GYM\p"
	.string "CLAIR'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

JohtoSign_BlackthornGym_EventScript_Statue2::
	msgbox JohtoSign_BlackthornGym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_BlackthornGym_Text_GymStatue::
	.string "BLACKTHORN CITY POKéMON GYM$"

JohtoSign_BlackthornGym_EventScript_Statue::
	lock
	goto_if_defeated TRAINER_JOHTO_LEADER_CLAIR, JohtoSign_BlackthornGym_EventScript_Statue2
	msgbox JohtoSign_BlackthornGym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_RuinsOfAlph_PuzzleAndRewardChambers_Text_Statue::
	.string "It's a replica of an ancient\n"
	.string "POKéMON.$"

JohtoSign_RuinsOfAlph_PuzzleAndRewardChambers_MapScript_StatueDescription::
	lock
	msgbox JohtoSign_RuinsOfAlph_PuzzleAndRewardChambers_Text_Statue, MSGBOX_DEFAULT
	release
	closemessage
	end

JohtoSign_CherrygroveCity_Text_CitySign::
	.string "CHERRYGROVE CITY\p"
	.string "The City of Cute, Fragrant\n"
	.string "Flowers$"

JohtoSign_CherryGroveCity_EventScript_Sign::
	lock
	msgbox JohtoSign_CherrygroveCity_Text_CitySign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_CianwoodCity_Text_Sign::
	.string "CIANWOOD CITY\p"
	.string "A Port Surrounded by Rough Seas$"

JohtoSign_CianwoodCity_EventScript_CitySign::
	lock
	msgbox JohtoSign_CianwoodCity_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_CianwoodCity_Text_PharmacySign::
	.string "500 Years of Tradition\p"
	.string "CIANWOOD CITY PHARMACY\p"
	.string "We Await Your Medicinal Queries$"

JohtoSign_CianwoodCity_EventScript_Pharmacy::
	lock
	msgbox JohtoSign_CianwoodCity_Text_PharmacySign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_CianwoodCity_Text_GymSign::
	.string "CIANWOOD CITY POKéMON GYM\p"
	.string "LEADER: CHUCK\p"
	.string "His Roaring Fists Do the Talking$"

JohtoSign_CianwoodCity_EventScript_GymSign::
	lock
	msgbox JohtoSign_CianwoodCity_Text_GymSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_CianwoodGym_Text_GymStatueCertified::
	.string "CIANWOOD CITY POKéMON GYM\p"
	.string "CHUCK'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

JohtoSign_CianwoodGym_EventScript_Statue2::
	msgbox JohtoSign_CianwoodGym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_CianwoodGym_Text_GymStatue::
	.string "CIANWOOD CITY POKéMON GYM$"

JohtoSign_CianwoodGym_EventScript_Statue::
	lock
	goto_if_defeated TRAINER_JOHTO_LEADER_CHUCK, JohtoSign_CianwoodGym_EventScript_Statue2
	msgbox JohtoSign_CianwoodGym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_EcruteakCity_Text_GymSign::
	.string "ECRUTEAK CITY POKéMON GYM\n"
	.string "LEADER: MORTY\p"
	.string "The Mystic Seer of the Future$"

JohtoSign_EcruteakCity_EventScript_GymSign::
	lock
	msgbox JohtoSign_EcruteakCity_Text_GymSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_EcruteakCity_Text_DanceTheaterSign::
	.string "ECRUTEAK DANCE THEATER$"

JohtoSign_EcruteakCity_EventScript_TheaterSign::
	lock
	msgbox JohtoSign_EcruteakCity_Text_DanceTheaterSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_EcruteakCity_Text_OfficeSign::
	.string "Barrier Station to TIN TOWER\p"
	.string "No Trespassing by the Unworthy.$"

JohtoSign_EcruteakCity_EventScript_OfficeSign::
	lock
	msgbox JohtoSign_EcruteakCity_Text_OfficeSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_EcruteakCity_Text_BurnedTowerSign::
	.string "BURNED TOWER\p"
	.string "It was destroyed by a mysterious\n"
	.string "fire.\p"
	.string "Please stay away, as it is unsafe.$"

JohtoSign_EcruteakCity_EventScript_BurnedSign::
	lock
	msgbox JohtoSign_EcruteakCity_Text_BurnedTowerSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_EcruteakCity_Text_Sign::
	.string "ECRUTEAK CITY\n"
	.string "A Historical City\p"
	.string "Where the Past Meets the Present$"

JohtoSign_EcruteakCity_EventScript_CitySign::
	lock
	msgbox JohtoSign_EcruteakCity_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_EcruteakCity_Gym_Text_GymStatueCertified::
	.string "ECRUTEAK CITY POKéMON GYM\p"
	.string "MORTY'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

JohtoSign_EcruteakCity_Gym_EventScript_Statue2::
	msgbox JohtoSign_EcruteakCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_EcruteakCity_Gym_Text_GymStatue::
	.string "ECRUTEAK CITY POKéMON GYM$"

JohtoSign_EcruteakCity_Gym_EventScript_Statue::
	lock
	goto_if_defeated TRAINER_JOHTO_LEADER_MORTY, JohtoSign_EcruteakCity_Gym_EventScript_Statue2
	msgbox JohtoSign_EcruteakCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_Ecruteak_Text_HistoryBook::
	.string "HISTORY OF ECRUTEAK\p"
	.string "Want to read it?$"

JohtoSign_Ecruteak_Text_TwoTowers::
	.string "In ECRUTEAK, there were two towers.\p"
	.string "Each tower was the roost of\n"
	.string "powerful flying POKéMON.\p"
	.string "But one of the towers burned to\n"
	.string "the ground.\p"
	.string "The two POKéMON haven't been seen\n"
	.string "since…\p"
	.string "Keep reading?$"

JohtoSign_Ecruteak_Text_ThreeMon::
	.string "ECRUTEAK was also home to three\n"
	.string "POKéMON that raced around the town.\p"
	.string "They were said to have been born\n"
	.string "of water, lightning and fire.\p"
	.string "But they could not contain their\n"
	.string "excessive power.\p"
	.string "So they say the three ran like the\n"
	.string "wind off into the grassland.$"

JohtoSign_EcruteakCity_House2_EventScript_Book3::
	msgbox JohtoSign_Ecruteak_Text_ThreeMon, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_EcruteakCity_House2_EventScript_Book2::
	msgbox JohtoSign_Ecruteak_Text_TwoTowers, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, JohtoSign_EcruteakCity_House2_EventScript_Book3
	release
	closemessage
	end

JohtoSign_EcruteakCity_House2_EventScript_Book::
	lock
	msgbox JohtoSign_Ecruteak_Text_HistoryBook, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, JohtoSign_EcruteakCity_House2_EventScript_Book2
	closemessage
	release
	end

JohtoSign_EcruteakCity_SageOffice1_Text_Sign::
	.string "The bell of tin rings clearly for\n"
	.string "those under the tower's wing.$"

JohtoSign_EcruteakCity_SageOffice1_EventScript_Sign::
	msgbox JohtoSign_EcruteakCity_SageOffice1_Text_Sign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_EcruteakCity_Theater_Text_FancyPanel::
	.string "It's a fancy panel that's\n"
	.string "decorated with flowers.$"

JohtoSign_EcruteakCity_Theater_EventScript_FancyPanel::
	lock
	msgbox JohtoSign_EcruteakCity_Theater_Text_FancyPanel, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_GoldenrodCity_Text_RadioTowerSign::
	.string "GOLDENROD CITY RADIO TOWER$"

JohtoSign_GoldenrodCity_EventScript_SignRadio::
	lock
	msgbox JohtoSign_GoldenrodCity_Text_RadioTowerSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_Text_GameCornerSign::
	.string "Your Playground!\p"
	.string "GOLDENROD CITY GAME CORNER$"

JohtoSign_GoldenrodCity_EventScript_SignGameCorner::
	lock
	msgbox JohtoSign_GoldenrodCity_Text_GameCornerSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_Text_UndergroundSouthSign::
	.string "UNDERGROUND ENTRANCE$"

JohtoSign_GoldenrodCity_EventScript_SignUnderground::
	lock
	msgbox JohtoSign_GoldenrodCity_Text_UndergroundSouthSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_Text_GymSign::
	.string "GOLDENROD CITY POKéMON GYM\n"
	.string "LEADER: WHITNEY\p"
	.string "The Incredibly Pretty Girl!$"

JohtoSign_GoldenrodCity_EventScript_SignGym::
	lock
	msgbox JohtoSign_GoldenrodCity_Text_GymSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_Text_FlowerShopSign::
	.string "Blooming Beautiful FLOWER SHOP$"

JohtoSign_GoldenrodCity_EventScript_SignFlower::
	lock
	msgbox JohtoSign_GoldenrodCity_Text_FlowerShopSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_Text_DeptStoreSign::
	.string "Full Selection of POKéMON Goods!\p"
	.string "GOLDENROD CITY DEPT.STORE$"

JohtoSign_GoldenrodCity_EventScript_SignDept::
	lock
	msgbox JohtoSign_GoldenrodCity_Text_DeptStoreSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_Text_NameRaterSign::
	.string "BILL'S HOUSE$"

JohtoSign_GoldenrodCity_EventScript_NameRaterSign::
	msgbox JohtoSign_GoldenrodCity_Text_NameRaterSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_GoldenrodDeptStore1_Text_Directory::
	.string "1F SERVICE COUNTER\n"
	.string "YOU ARE HERE.\p"
	.string "2F TRAINER'S MARKET\p"
	.string "3F BATTLE COLLECTION\p"
	.string "4F MEDICINE BOX\p"
	.string "5F POKéMON ITEMS\p"
	.string "6F TRANQUIL SQUARE\p"
	.string "ROOFTOP LOOKOUT$"

JohtoSign_GoldenrodDeptStore1_EventScript_Directory::
	lock
	msgbox JohtoSign_GoldenrodDeptStore1_Text_Directory, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodDeptStore_Text_2FDirectory::
	.string "Your Travel Companion\p"
	.string "2F TRAINER'S MARKET$"

JohtoSign_GoldenrodDeptStore2_EventScript_Sign::
	lock
	msgbox JohtoSign_GoldenrodDeptStore_Text_2FDirectory, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_GoldenrodDeptStore_Text_3FDirectory::
	.string "For Victory Seekers\p"
	.string "3F BATTLE COLLECTION$"

JohtoSign_GoldenrodDeptStore3_EventScript_Sign::
	lock
	msgbox JohtoSign_GoldenrodDeptStore_Text_3FDirectory, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_GoldenrodDeptStore_Text_4FDirectory::
	.string "Let Us Pump Up Your POKéMON!\p"
	.string "4F MEDICINE BOX$"

JohtoSign_GoldenrodDeptStore4_EventScript_Sign::
	lock
	msgbox JohtoSign_GoldenrodDeptStore_Text_4FDirectory, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_GoldenrodDeptStore_Text_5FDirectory::
	.string "Customize Your POKéMON\p"
	.string "5F POKéMON ITEMS$"

JohtoSign_GoldenrodDeptStore5_EventScript_Sign::
	lock
	msgbox JohtoSign_GoldenrodDeptStore_Text_5FDirectory, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_GoldenrodDeptStore_Text_6FDirectory::
	.string "Take a Break from Shopping!\p"
	.string "6F TRANQUIL SQUARE$"

JohtoSign_GoldenrodDeptStore6_EventScript_Sign::
	lock
	msgbox JohtoSign_GoldenrodDeptStore_Text_6FDirectory, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_GoldenrodCity_Gym_Text_GymStatueCertified::
	.string "GOLDENROD TOWN POKéMON GYM\p"
	.string "WHITNEY'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

JohtoSign_GoldenrodCity_Gym_EventScript_Statue2::
	msgbox JohtoSign_GoldenrodCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_GoldenrodCity_Gym_Text_GymStatue::
	.string "GOLDENROD POKéMON GYM$"

JohtoSign_GoldenrodCity_Gym_EventScript_Statue::
	lock
	goto_if_defeated TRAINER_JOHTO_LEADER_WHITNEY, JohtoSign_GoldenrodCity_Gym_EventScript_Statue2
	msgbox JohtoSign_GoldenrodCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_RadioTower1F_Text_Directory::
	.string "1F RECEPTION\n"
	.string "2F SALES\p"
	.string "3F PERSONNEL\n"
	.string "4F PRODUCTION\p"
	.string "5F DIRECTOR'S OFFICE$"

JohtoSign_GoldenrodCity_RadioTower_1F_EventScript_Sign::
	lock
	msgbox JohtoSign_RadioTower1F_Text_Directory, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_RadioTower_2F_Text_SalesSign::
	.string "2F SALES$"

JohtoSign_GoldenrodCity_RadioTower_2F_EventScript_Sign1::
	lock
	msgbox JohtoSign_GoldenrodCity_RadioTower_2F_Text_SalesSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_RadioTower_2F_Text_OakTalkSign::
	.string "PROF.OAK'S POKéMON TALK\p"
	.string "The Hottest Show on the Air!$"

JohtoSign_GoldenrodCity_RadioTower_2F_EventScript_Sign2::
	lock
	msgbox JohtoSign_GoldenrodCity_RadioTower_2F_Text_OakTalkSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_RadioTower_3F_Text_PokemonMusicSign::
	.string "POKéMON MUSIC with Host DJ BEN$"

JohtoSign_GoldenrodCity_RadioTower_3F_EventScript_Sign2::
	lock
	msgbox JohtoSign_GoldenrodCity_RadioTower_3F_Text_PokemonMusicSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_RadioTower_3F_Text_PersonnelSign::
	.string "3F PERSONNEL$"

JohtoSign_GoldenrodCity_RadioTower_3F_EventScript_Sign1::
	lock
	msgbox JohtoSign_GoldenrodCity_RadioTower_3F_Text_PersonnelSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_RadioTower_4F4_Text_ProductionSign::
	.string "4F PRODUCTION$"

JohtoSign_GoldenrodCity_RadioTower_4F4_EventScript_Sign2::
	lock
	msgbox JohtoSign_GoldenrodCity_RadioTower_4F4_Text_ProductionSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_GoldenrodCity_RadioTower_4F4_Text_Studio2Sign::
	.string "4F STUDIO 2$"

JohtoSign_GoldenrodCity_RadioTower_4F4_EventScript_Sign1::
	lock
	msgbox JohtoSign_GoldenrodCity_RadioTower_4F4_Text_Studio2Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_IcePath_B1F_Text_Sign::
	.string "FRAGILE ICE\n"
	.string "It breaks as soon as you step on it.$"

JohtoSign_IcePath_B1F_EventScript_Sign::
	msgbox JohtoSign_IcePath_B1F_Text_Sign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_IlexForest_Text_Signpost::
	.string "ILEX FOREST is so overgrown with\n"
	.string "trees that you can't see the sky.\p"
	.string "Please watch out for items that may\n"
	.string "have been dropped.$"

JohtoSign_IlexForest_EventScript_Sign::
	lock
	msgbox JohtoSign_IlexForest_Text_Signpost, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_LakeOfRage_Text_Sign::
	.string "LAKE OF RAGE,\n"
	.string "also known as GYARADOS LAKE.$"

JohtoSign_LakeOfRage_EventScript_Sign1::
	msgbox JohtoSign_LakeOfRage_Text_Sign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_LakeOfRage_Text_FishingGuruSign::
	.string "FISHING GURU'S HOUSE$"

JohtoSign_LakeOfRage_EventScript_Sign2::
	msgbox JohtoSign_LakeOfRage_Text_FishingGuruSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_MahoganyTown_Gym_Text_GymStatueCertified::
	.string "MAHOGANY TOWN POKéMON GYM\p"
	.string "PRYCE'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

JohtoSign_MahoganyTown_Gym_EventScript_Statue2::
	msgbox JohtoSign_MahoganyTown_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_MahoganyTown_Gym_Text_GymStatue::
	.string "MAHOGANY TOWN POKéMON GYM$"

JohtoSign_MahoganyTown_Gym_EventScript_Statue::
	lock
	goto_if_defeated TRAINER_JOHTO_LEADER_PRYCE, JohtoSign_MahoganyTown_Gym_EventScript_Statue2
	msgbox JohtoSign_MahoganyTown_Gym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_MahoganyTown_Text_Sign::
	.string "MAHOGANY TOWN\p"
	.string "Welcome to the Home of the Ninja$"

JohtoSign_MahoganyTown_EventScript_Sign::
	lock
	msgbox JohtoSign_MahoganyTown_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_MahoganyTown_Text_RagecandybarSign::
	.string "While visiting MAHOGANY TOWN, try\n"
	.string "a RAGECANDYBAR!$"

JohtoSign_MahoganyTown_EventScript_CandybarSign::
	lock
	msgbox JohtoSign_MahoganyTown_Text_RagecandybarSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_MahoganyTown_Text_GymSign::
	.string "MAHOGANY TOWN POKéMON GYM\p"
	.string "LEADER: PRYCE\p"
	.string "The Teacher of Winter's Harshness$"

JohtoSign_MahoganyTown_EventScript_GymSign::
	lock
	msgbox JohtoSign_MahoganyTown_Text_GymSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_MtSilver_Outside_Text_Sign::
	.string "MT. SILVER$"

JohtoSign_MtSilver_Outside_EventScript_Sign::
	msgbox JohtoSign_MtSilver_Outside_Text_Sign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_NationalPark_BugContest_Text_Trash::
	.string "Nothing here.$"

JohtoSign_NationalPark_BugContest_EventScript_Trash::
	lock
	msgbox JohtoSign_NationalPark_BugContest_Text_Trash, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_NationalParkBugContest_Text_Sign_RelaxationSquare::
	.string "RELAXATION SQUARE\n"
	.string "NATIONAL PARK$"

JohtoSign_NationalPark_BugContest_EventScript_RelaxationSquare::
	lock
	msgbox JohtoSign_NationalParkBugContest_Text_Sign_RelaxationSquare, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_NationalParkBugContest_Text_Sign_BattleNotice::
	.string "What is this notice?\p"
	.string "Please battle only in the grass.\p"
	.string "NATIONAL PARK WARDEN'S OFFICE$"

JohtoSign_NationalPark_BugContest_EventScript_BattleSign::
	lock
	msgbox JohtoSign_NationalParkBugContest_Text_Sign_BattleNotice, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_NationalParkBugContest_Text_TrainerTips::
	.string "The NATIONAL PARK has different\n"
	.string "POKéMON during the BUG-CATCHING\l"
	.string "CONTEST.$"

JohtoSign_NationalPark_BugContest_EventScript_TrainerTips::
	lock
	msgbox JohtoSign_NationalParkBugContest_Text_TrainerTips, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_NewBarkTown_Text_Sign::
	.string "NEW BARK TOWN\p"
	.string "The Town Where the Winds of\n"
	.string "a New Beginning Blow$"

JohtoSign_NewBarkTown_EventScript_TownSign::
	msgbox JohtoSign_NewBarkTown_Text_Sign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_NewBarkTown_Text_Door::
	.string "The door is locked.$"

JohtoSign_NewBarkTown_EventScript_Door::
	goto_if_set FLAG_ELM_REAR_LAB_OPEN, JohtoSign_NewBarkTown_RearDoorOpen
	msgbox JohtoSign_NewBarkTown_Text_Door, MSGBOX_SIGN
	closemessage
	end

JohtoSign_NewBarkTown_RearDoorOpen:
	msgbox JohtoSign_NewBarkTown_Text_RearDoorOpen, MSGBOX_SIGN
	closemessage
	end

JohtoSign_NewBarkTown_Text_RearDoorOpen:
	.string "The door is open!$"

JohtoSign_NewBarkTown_Text_PlayersHouse::
	.string "{PLAYER}'S HOUSE$"

JohtoSign_NewBarkTown_EventScript_PlayersHouseMailbox::
	msgbox JohtoSign_NewBarkTown_Text_PlayersHouse, MSGBOX_SIGN
	closemessage
	end

JohtoSign_NewBarkTown_Text_ElmsHouse::
	.string "PROF.ELM'S HOUSE$"

JohtoSign_NewBarkTown_EventScript_ElmsHouseMailbox::
	msgbox JohtoSign_NewBarkTown_Text_ElmsHouse, MSGBOX_SIGN
	closemessage
	end

JohtoSign_NewBarkTown_Text_LabSign::
	.string "PROF.ELM'S LAB$"

JohtoSign_NewBarkTown_EventScript_LabSign::
	msgbox JohtoSign_NewBarkTown_Text_LabSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_LittlerootTown_ProfessorBirchsLab_Text_PCUsedForResearch::
	.string "It's a PC used for research.\n"
	.string "Better not mess around with it.$"

JohtoSign_LittlerootTown_ProfessorBirchsLab_EventScript_PC::
	msgbox JohtoSign_LittlerootTown_ProfessorBirchsLab_Text_PCUsedForResearch, MSGBOX_SIGN
	closemessage
	end

JohtoSign_LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine::
	.string "It's a serious-looking machine.\n"
	.string "The PROF must use this for research.$"

JohtoSign_LittlerootTown_ProfessorBirchsLab_EventScript_Machine::
	msgbox JohtoSign_LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine, MSGBOX_SIGN
	closemessage
	end

JohtoSign_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon::
	.string "It's crammed with books on POKéMON.$"

JohtoSign_LittlerootTown_ProfessorBirchsLab_EventScript_Bookshelf::
	msgbox JohtoSign_LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	closemessage
	end

JohtoSign_NewBarkTown_PlayersHouse_2F_Text_NES::
	.string "{PLAYER} played with the NES.\p"
	.string "…Okay!\n"
	.string "It's time to go!$"

JohtoSign_NewBarkTown_PlayersHouse_2F_EventScript_NES::
	msgbox JohtoSign_NewBarkTown_PlayersHouse_2F_Text_NES, MSGBOX_SIGN
	closemessage
	end

JohtoSign_OlivineCity_Text_GymSign::
	.string "OLIVINE CITY POKéMON GYM\n"
	.string "LEADER: JASMINE\p"
	.string "The Steel-Clad Defense Girl$"

JohtoSign_OlivineCity_EventScript_GymSign::
	lock
	msgbox JohtoSign_OlivineCity_Text_GymSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_OlivineCity_Text_LighthouseSign::
	.string "OLIVINE LIGHTHOUSE\n"
	.string "Also known as the GLITTER\l"
	.string "LIGHTHOUSE$"

JohtoSign_OlivineCity_EventScript_LighthouseSign::
	lock
	msgbox JohtoSign_OlivineCity_Text_LighthouseSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_OlivineCity_Text_PortSign::
	.string "OLIVINE PORT\n"
	.string "FAST SHIP PIER$"

JohtoSign_OlivineCity_EventScript_PortSign::
	lock
	msgbox JohtoSign_OlivineCity_Text_PortSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_OlivineCity_Text_Sign::
	.string "OLIVINE CITY\p"
	.string "The Port Closest to Foreign Lands$"

JohtoSign_OlivineCity_EventScript_Sign::
	lock
	msgbox JohtoSign_OlivineCity_Text_Sign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_OlivineCity_Text_CafeSign::
	.string "OLIVINE CAFE\n"
	.string "WHERE STRONG SAILORS ENJOY\l"
	.string "HEARTY MEALS OF STRENGTH$"

JohtoSign_OlivineCity_EventScript_CafeSign::
	msgbox JohtoSign_OlivineCity_Text_CafeSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_OlivineCity_Gym_Text_GymStatueCertified::
	.string "OLIVINE CITY POKéMON GYM\p"
	.string "JASMINE'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

JohtoSign_OlivineCity_Gym_EventScript_Statue2::
	msgbox JohtoSign_OlivineCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_OlivineCity_Gym_Text_GymStatue::
	.string "OLIVINE CITY POKéMON GYM$"

JohtoSign_OlivineCity_Gym_EventScript_Statue::
	lock
	goto_if_defeated TRAINER_JOHTO_LEADER_JASMINE, JohtoSign_OlivineCity_Gym_EventScript_Statue2
	msgbox JohtoSign_OlivineCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_DayOfWeekSiblingsHouse_Text_Pokedex1::
	.string "There's something written here.\p"
	.string "Read it?$"

JohtoSign_DayOfWeekSiblingsHouse_Text_Pokedex2::
	.string "To my brothers and sisters:\p"
	.string "We take pride in serving POKéMON\n"
	.string "trainers.\p"
	.string "When trainers talk to you, give\n"
	.string "them something useful.\p"
	.string "Love,\n"
	.string "MONICA\p"
	.string "Keep reading?$"

JohtoSign_DayOfWeekSiblingsHouse_Text_Pokedex3::
	.string "Monday, MONICA\n"
	.string "ROUTE 40\p"
	.string "Tuesday, TUSCANY\n"
	.string "ROUTE 29\p"
	.string "Wednesday, WESLEY\n"
	.string "LAKE OF RAGE\p"
	.string "Thursday, ARTHUR\n"
	.string "ROUTE 36\p"
	.string "Friday, FRIEDA\n"
	.string "ROUTE 32\p"
	.string "Saturday, SANTOS\n"
	.string "BLACKTHORN CITY\p"
	.string "Sunday, SUNNY\n"
	.string "ROUTE 37$"

JohtoSign_Route26_House2_EventScript_BookRead2::
	msgbox JohtoSign_DayOfWeekSiblingsHouse_Text_Pokedex3, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_Route26_House2_EventScript_BookRead::
	msgbox JohtoSign_DayOfWeekSiblingsHouse_Text_Pokedex2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, JohtoSign_Route26_House2_EventScript_BookRead2
	closemessage
	release
	end

JohtoSign_Route26_House2_EventScript_Book::
	lock
	msgbox JohtoSign_DayOfWeekSiblingsHouse_Text_Pokedex1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, JohtoSign_Route26_House2_EventScript_BookRead
	closemessage
	release
	end

JohtoSign_TohjoFalls_Text_Sign::
	.string "TOHJO FALLS\n"
	.string "GATEWAY TO THE POKéMON LEAGUE$"

JohtoSign_Route27_EventScript_TohjoFallsSign::
	msgbox JohtoSign_TohjoFalls_Text_Sign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route28_Text_Sign::
	.string "ROUTE 28$"

JohtoSign_Route28_EventScript_Sign::
	msgbox JohtoSign_Route28_Text_Sign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route29_Text_Sign1::
	.string "ROUTE 29\p"
	.string "CHERRYGROVE CITY - NEW BARK TOWN$"

JohtoSign_Route29_EventScript_Sign::
	lock
	msgbox JohtoSign_Route29_Text_Sign1, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route30_Text_Sign::
	.string "ROUTE 30\p"
	.string "VIOLET CITY - CHERRYGROVE CITY$"

JohtoSign_Route30_EventScript_Sign::
	lock
	msgbox JohtoSign_Route30_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route30_Text_TrainerTips::
	.string "TRAINER TIPS\p"
	.string "No stealing other people's\n"
	.string "POKéMON!\p"
	.string "POKé BALLS are to be thrown\n"
	.string "only at wild POKéMON!$"

JohtoSign_Route30_EventScript_TrainerTips::
	lock
	msgbox JohtoSign_Route30_Text_TrainerTips, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route30_Text_Mailbox::
	.string "MR.POKéMON's House$"

JohtoSign_Route30_EventScript_Mailbox::
	msgbox JohtoSign_Route30_Text_Mailbox, MSGBOX_SIGN
	closemessage
	end

JohtoSign_MrPokemonHouse_Text_StrangeCoins::
	.string "A whole pile of strange coins!\p"
	.string "Maybe they're from another\n"
	.string "country…$"

JohtoSign_MrPokemonHouse_EventScript_Coins::
	lock
	msgbox JohtoSign_MrPokemonHouse_Text_StrangeCoins, MSGBOX_SIGN
	release
	closemessage
	end

JohtoSign_MrPokemonHouse_Text_ForeignMagazines::
	.string "It's packed with foreign\n"
	.string "magazines.\p"
	.string "Can't even read their titles…$"

JohtoSign_MrPokemonHouse_EventScript_Magazine::
	lock
	msgbox JohtoSign_MrPokemonHouse_Text_ForeignMagazines, MSGBOX_SIGN
	release
	closemessage
	end

JohtoSign_Route31_Text_Sign::
	.string "ROUTE 31\p"
	.string "VIOLET CITY - CHERRYGROVE CITY$"

JohtoSign_Route31_EventScript_Sign::
	lock
	msgbox JohtoSign_Route31_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route31_Text_DarkCaveSign::
	.string "DARK CAVE$"

JohtoSign_Route31_EventScript_DarkCaveSign::
	lock
	msgbox JohtoSign_Route31_Text_DarkCaveSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route32_Text_Sign1::
	.string "ROUTE 32\p"
	.string "VIOLET CITY - AZALEA TOWN$"

JohtoSign_Route32_EventScript_Sign1::
	lock
	msgbox JohtoSign_Route32_Text_Sign1, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route32_Text_Sign2::
	.string "RUINS OF ALPH\n"
	.string "EAST ENTRANCE$"

JohtoSign_Route32_EventScript_Sign2::
	lock
	msgbox JohtoSign_Route32_Text_Sign2, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route32_Text_Sign3::
	.string "UNION CAVE\n"
	.string "AHEAD$"

JohtoSign_Route32_EventScript_Sign3::
	lock
	msgbox JohtoSign_Route32_Text_Sign3, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route34_Text_TrainerTips::
	.string "TRAINER TIPS\p"
	.string "BERRY trees grow new BERRIES\n"
	.string "several times a day.\p"
	.string "Note which trees bear which\n"
	.string "BERRIES.$"

JohtoSign_Route34_EventScript_Sign3::
	lock
	msgbox JohtoSign_Route34_Text_TrainerTips, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route34_Text_Sign_DayCare::
	.string "DAY-CARE\p"
	.string "LET US RAISE YOUR POKéMON FOR YOU!$"

JohtoSign_Route34_EventScript_Sign2::
	lock
	msgbox JohtoSign_Route34_Text_Sign_DayCare, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route34_Text_Sign_Route34::
	.string "ROUTE 34\n"
	.string "GOLDENROD CITY - AZALEA TOWN\p"
	.string "ILEX FOREST SOMEWHERE BETWEEN$"

JohtoSign_Route34_EventScript_Sign1::
	lock
	msgbox JohtoSign_Route34_Text_Sign_Route34, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route34_DayCare_Text_Bookshelf1::
	.string "A dictionary!\p"
	.string "{PLAYER} opened the dictionary to\n"
	.string "a random page.\p"
	.string "'BABE'\n"
	.string "A noun, meaning infant or baby.\p"
	.string "{PLAYER} put away the dictionary.$"

JohtoSign_Route34_DayCare_Bookshelf1::
	msgbox JohtoSign_Route34_DayCare_Text_Bookshelf1, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route34_DayCare_Text_Bookshelf2::
	.string "A book about POKéMON!\p"
	.string "{PLAYER} flipped through\n"
	.string "the book.\p"
	.string "It must have the word\n"
	.string "POKéMON written on every page.\p"
	.string "{PLAYER} put away the book.$"

JohtoSign_Route34_DayCare_Bookshelf2::
	msgbox JohtoSign_Route34_DayCare_Text_Bookshelf2, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route34_DayCare_Text_Bookshelf4::
	.string "A book of POKéMON abilities!\p"
	.string "{PLAYER} flipped through\n"
	.string "the book.\p"
	.string "PICHU -> STATIC\l"
	.string "CLEFFA -> CUTE CHARM\l"
	.string "IGGLYBUFF -> CUTE CHARM\l"
	.string "TYROGUE -> GUTS\l"
	.string "SMOOCHUM -> OBLIVIOUS\l"
	.string "ELEKID -> STATIC\l"
	.string "MAGBY -> FLAME BODY\p"
	.string "{PLAYER} put away the book.$"

JohtoSign_Route34_DayCare_Bookshelf4::
	msgbox JohtoSign_Route34_DayCare_Text_Bookshelf4, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route34_DayCare_Text_Bookshelf3::
	.string "A book of word assocations!\p"
	.string "{PLAYER} flipped through\n"
	.string "the book.\p"
	.string "PICHU -> CUTE\l"
	.string "CLEFFA -> CUTE\l"
	.string "IGGLYBUFF -> SONG\l"
	.string "TYROGUE -> FIGHTING\l"
	.string "SMOOCHUM -> ICE\l"
	.string "ELEKID -> ELECTRIC\l"
	.string "MAGBY -> FIRE\p"
	.string "{PLAYER} put away the book.$"

JohtoSign_Route34_DayCare_Bookshelf3::
	msgbox JohtoSign_Route34_DayCare_Text_Bookshelf3, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route35_Text_Sign2::
	.string "NATIONAL PARK GATE$"

JohtoSign_Route35_EventScript_Sign2::
	lock
	msgbox JohtoSign_Route35_Text_Sign2, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route35_Text_Sign::
	.string "ROUTE 35$"

JohtoSign_Route35_EventScript_Sign1::
	lock
	msgbox JohtoSign_Route35_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route36_Text_Sign_RuinsNorth::
	.string "RUINS OF ALPH\n"
	.string "NORTH ENTRANCE$"

JohtoSign_Route36_EventScript_Sign::
	lock
	msgbox JohtoSign_Route36_Text_Sign_RuinsNorth, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route36_Text_Tips1::
	.string "TRAINER TIPS\n"
	.string "POKéMON stats vary--even within\l"
	.string "the same species.\p"
	.string "Their stats may be similar at first.\p"
	.string "However, differences will become\n"
	.string "pronounced as the POKéMON grow.$"

JohtoSign_Route36_EventScript_Sign2::
	lock
	msgbox JohtoSign_Route36_Text_Tips1, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route37_Text_Sign::
	.string "ROUTE 37\n"
	.string "ECRUTEAK CITY AHEAD$"

JohtoSign_Route37_EventScript_Sign::
	lock
	msgbox JohtoSign_Route37_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route38_Text_Sign::
	.string "ROUTE 38\p"
	.string "OLIVINE CITY - ECRUTEAK CITY$"

JohtoSign_Route38_EventScript_Sign1::
	lock
	msgbox JohtoSign_Route38_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route38_Text_WaterSign::
	.string "NO SWIMMING OR FISHING.\n"
	.string "WATER FOR FARMING ONLY.\p"
	.string "-ECRUTEAK COUNCIL$"

JohtoSign_Route38_EventScript_Sign2::
	lock
	msgbox JohtoSign_Route38_Text_WaterSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route39_Text_TrainerTips::
	.string "TRAINER TIPS\p"
	.string "Use HEADBUTT on trees to shake\n"
	.string "POKéMON out.\p"
	.string "Different kinds of POKéMON\n"
	.string "drop out of trees.\p"
	.string "Use HEADBUTT on any tree\n"
	.string "you see!$"

JohtoSign_Route39_EventScript_Sign3::
	lock
	msgbox JohtoSign_Route39_Text_TrainerTips, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route39_Text_Sign::
	.string "ROUTE 39\p"
	.string "OLIVINE CITY - ECRUTEAK CITY$"

JohtoSign_Route39_EventScript_Sign1::
	lock
	msgbox JohtoSign_Route39_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route39_Text_MoomooFarmSign::
	.string "MOOMOO FARM\p"
	.string "Enjoy Our Fresh and Tasty Milk$"

JohtoSign_Route39_EventScript_Sign2::
	lock
	msgbox JohtoSign_Route39_Text_MoomooFarmSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route42_Text_MtMortarSign1::
	.string "MT.MORTAR\p"
	.string "WATERFALL CAVE INSIDE$"

JohtoSign_Route42_EventScript_MortarSign::
	lock
	msgbox JohtoSign_Route42_Text_MtMortarSign1, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route42_Text_Sign1::
	.string "ROUTE 42\p"
	.string "ECRUTEAK CITY - MAHOGANY TOWN$"

JohtoSign_Route42_EventScript_Sign::
	lock
	msgbox JohtoSign_Route42_Text_Sign1, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_Route43_Sign2::
	.string "ROUTE 43\p"
	.string "LAKE OF RAGE - MAHOGANY TOWN$"

JohtoSign_Route43_EventScript_Sign1::
	msgbox JohtoSign_Route43_Sign2, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route43_TrainerTips::
	.string "TRAINER TIPS\p"
	.string "All POKéMON have pros and cons\n"
	.string "depending on their types.\p"
	.string "If their types differ, a higher-\n"
	.string "level POKéMON may lose in battle.\p"
	.string "Learn which types are strong and\n"
	.string "weak against your POKéMON's type.$"

JohtoSign_Route43_EventScript_Sign2::
	msgbox JohtoSign_Route43_TrainerTips, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route44_Text_Sign1::
	.string "ROUTE 44\n"
	.string "ICE PATH AHEAD$"

JohtoSign_Route44_EventScript_Sign1::
	msgbox JohtoSign_Route44_Text_Sign1, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route44_Text_Sign2::
	.string "ROUTE 44\p"
	.string "MAHOGANY TOWN - BLACKTHORN CITY$"

JohtoSign_Route44_EventScript_Sign2::
	msgbox JohtoSign_Route44_Text_Sign2, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route45_Text_Sign::
	.string "ROUTE 45\n"
	.string "MOUNTAIN RD. AHEAD$"

JohtoSign_Route45_EventScript_Sign::
	msgbox JohtoSign_Route45_Text_Sign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_Route46_Text_Sign::
	.string "ROUTE 46\n"
	.string "MOUNTAIN RD. AHEAD$"

JohtoSign_Route46_EventScript_Sign::
	lock
	msgbox JohtoSign_Route46_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_RuinsOfAlph_PuzzleAndRewardChambers_Text_UnownText::
	.string "It's UNOWN text!$"

JohtoSign_RuinsOfAlph_PuzzleAndRewardChambers_MapScript_UnownText::
	lock
	msgbox JohtoSign_RuinsOfAlph_PuzzleAndRewardChambers_Text_UnownText, MSGBOX_DEFAULT
	release
	closemessage
	end

JohtoSign_RuinsOfAlph_Lab_Text_Fossils::
	.string "Fossils found within the RUINS.\n"
	.string "Maybe there are more somewhere…$"

JohtoSign_RuinsOfAlph_Lab_EventScript_Fossils::
	lock
	msgbox JohtoSign_RuinsOfAlph_Lab_Text_Fossils, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_RuinsOfAlph_Outside_Text_MainSign::
	.string "RUINS OF ALPH\n"
	.string "VISITORS WELCOME$"

JohtoSign_RuinsOfAlph_Outside_EventScript_Sign1::
	lock
	msgbox JohtoSign_RuinsOfAlph_Outside_Text_MainSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_RuinsOfAlph_Outside_Text_ResearchSign::
	.string "RUINS OF ALPH RESEARCH CENTER\p"
	.string "THE AUTHORITY ON THE\n"
	.string "RUINS OF ALPH$"

JohtoSign_RuinsOfAlph_Outside_EventScript_Sign2::
	lock
	msgbox JohtoSign_RuinsOfAlph_Outside_Text_ResearchSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_RuinsOfAlph_Outside_Text_MysteryChamberSign::
	.string "MYSTERY STONE PANEL CHAMBER$"

JohtoSign_RuinsOfAlph_Outside_EventScript_Sign3::
	lock
	msgbox JohtoSign_RuinsOfAlph_Outside_Text_MysteryChamberSign, MSGBOX_SIGN
	closemessage
	release
	end

JohtoSign_SproutTower_Text_2F_Statue::
	.string "A POKéMON statue…\p"
	.string "It looks very distinguished.$"

JohtoSign_SproutTower_2F_EventScript_Statue::
	lock
	msgbox JohtoSign_SproutTower_Text_2F_Statue, MSGBOX_AUTOCLOSE
	release
	end

JohtoSign_SproutTower_Text_3F_Painting::
	.string "It's a powerful painting of a\n"
	.string "BELLSPROUT.$"

JohtoSign_SproutTower_3F_EventScript_Painting::
	lock
	msgbox JohtoSign_SproutTower_Text_3F_Painting, MSGBOX_AUTOCLOSE
	release
	end

JohtoSign_TohjoFalls_GiovanniRoom_Text_RadioObject::
	.string "A radio…\n"
	.string "The battery is dead…$"

JohtoSign_TohjoFalls_GiovanniRoom_EventScript_Radio::
	msgbox JohtoSign_TohjoFalls_GiovanniRoom_Text_RadioObject, MSGBOX_SIGN
	closemessage
	end

JohtoSign_VioletCity_Text_GymSign::
	.string "VIOLET CITY POKéMON GYM\p"
	.string "LEADER: FALKNER, The Elegant\n"
	.string "Master of Flying POKéMON$"

JohtoSign_VioletCity_EventScript_GymSign::
	msgbox JohtoSign_VioletCity_Text_GymSign, MSGBOX_SIGN
	closemessage
	end

JohtoSign_VioletCity_Gym_Text_GymStatueCertified::
	.string "VIOLET CITY POKéMON GYM\p"
	.string "FALKNER'S CERTIFIED TRAINERS:\n"
	.string "{PLAYER}$"

JohtoSign_VioletCity_Gym_EventScript_Statue2::
	msgbox JohtoSign_VioletCity_Gym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_VioletCity_Gym_Text_GymStatue::
	.string "VIOLET CITY POKéMON GYM$"

JohtoSign_VioletCity_Gym_EventScript_Statue::
	lock
	goto_if_defeated TRAINER_JOHTO_LEADER_FALKNER, JohtoSign_VioletCity_Gym_EventScript_Statue2
	msgbox JohtoSign_VioletCity_Gym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoSign_VioletCity_TrainerSchool_Text_Blackboard::
	.string "The blackboard describes\n"
	.string "POKéMON HM moves.\p"
	.string "HMs, once unlocked, don't need to\n"
	.string "be taught to be used.$"

JohtoSign_VioletCity_TrainerSchool_EventScript_BlackBoard::
	lock
	msgbox JohtoSign_VioletCity_TrainerSchool_Text_Blackboard, MSGBOX_DEFAULT
	closemessage
	release
	end

JohtoPokemonCenter_EventScript_Clock::
	lockall
	goto PlayersHouse_2F_EventScript_CheckWallClock

JohtoLab_EventScript_HealingMachine::
	lockall
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_eq VAR_RESULT, 0, JohtoLab_EventScript_EmptyHealingMachine
	call Common_EventScript_OutOfCenterPartyHeal
	releaseall
	end

JohtoLab_EventScript_EmptyHealingMachine:
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine, MSGBOX_DEFAULT
	closemessage
	releaseall
	end
