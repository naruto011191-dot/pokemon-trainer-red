TwoIsland_CapeBrink_House_Frlg_MapScripts::
	.byte 0

@ See move_tutors.inc

Text_UltimateMoveThatMon::
	.string "I perfected the ultimate move of\n"
	.string "its type…\p"
	.string "But will no one take it for\n"
	.string "future use?\p"
	.string "…Hm? Hmmm!\p"
	.string "Y-you…\n"
	.string "Th-that {STR_VAR_1}…$"

Text_JustMistaken::
	.string "…No…\n"
	.string "I was just mistaken.$"

Text_AllowMeToTeachMonUltimateMove::
	.string "Oh! This is the one!\n"
	.string "This is the POKéMON!\p"
	.string "This {STR_VAR_1} is worthy of\n"
	.string "learning my ultimate move!\p"
	.string "Will you allow it?\p"
	.string "Will you allow your {STR_VAR_1} to\n"
	.string "learn my {STR_VAR_2}?$"

Text_YouRejectIt::
	.string "Gaah! You reject it?\n"
	.string "No, I won't be dissuaded!$"

Text_LetMeConferUltimateMove::
	.string "You will allow it?\p"
	.string "Then, let me confer my ultimate\n"
	.string "{STR_VAR_2} on your {STR_VAR_1}.\p"
	.string "Ggggrah-awooo!$"

Text_TaughtMove::
	.string "Gasp, gasp, gasp…\p"
	.string "I didn't think I could teach that\n"
	.string "move while I still lived…$"

Text_MakeBestUseOfMove::
	.string "I implore you to make the best\n"
	.string "use of that move and gain power!$"

Text_PassedOnEverythingIKnow::
	.string "Gasp, gasp, gasp…\p"
	.string "I have no regrets now.\n"
	.string "I've passed on everything I know.\p"
	.string "Now I can live out my life knowing\n"
	.string "my work is done.$"

Text_FeelRejuvenated::
	.string "After I passed on my knowledge to\n"
	.string "you, I felt so much relief.\p"
	.string "In fact, I feel rejuvenated,\n"
	.string "as if I were younger again!$"

TwoIsland_CapeBrink_House_EventScript_RuinTreasure::
        lock
        goto_if_set FLAG_GOT_RUINOUS_QUARTET, TwoIsland_CapeBrink_House_EventScript_RuinTreasureEnd
        goto_if_unset FLAG_DEFEATED_NECROZMA_DAWN, TwoIsland_CapeBrink_House_EventScript_RuinTreasureDormant
        msgbox TwoIsland_CapeBrink_House_Text_RuinTreasureAwakens
        givemon SPECIES_WO_CHIEN, 40
        givemon SPECIES_CHIEN_PAO, 40
        givemon SPECIES_TING_LU, 40
        givemon SPECIES_CHI_YU, 40
        setflag FLAG_GOT_RUINOUS_QUARTET
        removeobject LOCALID_RUIN_TREASURE
        release
        end

TwoIsland_CapeBrink_House_EventScript_RuinTreasureEnd::
        release
        end

TwoIsland_CapeBrink_House_Text_RuinTreasureAwakens::
        .string "The ancient objects are coming\n"
        .string "to life as POKéMON!$"

TwoIsland_CapeBrink_House_EventScript_RuinTreasureDormant::
        msgbox TwoIsland_CapeBrink_House_Text_RuinTreasureDormant
        release
        end

TwoIsland_CapeBrink_House_Text_RuinTreasureDormant::
        .string "The bag holds ancient objects.\p"
        .string "A strange aura surrounds them,\n"
        .string "but they remain motionless.$"
