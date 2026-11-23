SixIsland_OutcastIsland_Frlg_MapScripts::
	.byte 0

SixIsland_OutcastIsland_EventScript_Rocket::
	trainerbattle_single TRAINER_TEAM_ROCKET_GRUNT_46, SixIsland_OutcastIsland_Text_RocketIntro, SixIsland_OutcastIsland_Text_RocketDefeat, SixIsland_OutcastIsland_EventScript_RocketDefeated
	end

SixIsland_OutcastIsland_EventScript_RocketDefeated::
	msgbox SixIsland_OutcastIsland_Text_RocketPostBattle
	closemessage
	removeobject LOCALID_OUTCAST_ISLAND_ROCKET
	releaseall
	end

SixIsland_OutcastIsland_Text_RocketIntro::
	.string "There're no rare POKéMON around\n"
	.string "these parts! Not a one!\p"
	.string "That burns me up, man.\n"
	.string "I'll take it out on you!$"

SixIsland_OutcastIsland_Text_RocketDefeat::
	.string "…Huh?$"

SixIsland_OutcastIsland_Text_RocketPostBattle::
	.string "So listen, you haven't seen any\n"
	.string "rare POKéMON, have you?$"

SixIsland_OutcastIsland_Text_TylorIntro::
	.string "I'm having no luck at all.\n"
	.string "A battle'd be a change of pace!$"

SixIsland_OutcastIsland_Text_TylorDefeat::
	.string "Nope, no luck at all…$"

SixIsland_OutcastIsland_Text_TylorPostBattle::
	.string "I can't very well go home without\n"
	.string "catching something, though.$"

SixIsland_OutcastIsland_Text_MymoIntro::
	.string "Gasp… Gasp…\p"
	.string "I swam here from SIX ISLE PORT\n"
	.string "in one go.$"

SixIsland_OutcastIsland_Text_MymoDefeat::
	.string "Gasp…\n"
	.string "Gasp…$"

SixIsland_OutcastIsland_Text_MymoPostBattle::
	.string "I'm only at the halfway point…\n"
	.string "I'm beat…$"

SixIsland_OutcastIsland_Text_NicoleIntro::
	.string "It's not so easy sending POKéMON\n"
	.string "out while swimming, you know?$"

SixIsland_OutcastIsland_Text_NicoleDefeat::
	.string "I didn't lose to you at swimming.\n"
	.string "This doesn't bother me.$"

SixIsland_OutcastIsland_Text_NicolePostBattle::
	.string "Are you headed for the island up\n"
	.string "past here?\p"
	.string "I didn't see anything interesting\n"
	.string "there.$"

SixIsland_OutcastIsland_Text_AvaIntro::
	.string "AVA: Let's have a two-on-two\n"
	.string "marine battle!$"

SixIsland_OutcastIsland_Text_AvaDefeat::
	.string "AVA: Oh, you're amazing!\n"
	.string "Even better, you're on your own!$"

SixIsland_OutcastIsland_Text_AvaPostBattle::
	.string "AVA: You know, I do prefer the\n"
	.string "sea over any pool.$"

SixIsland_OutcastIsland_Text_AvaNotEnoughMons::
	.string "AVA: You're challenging us to\n"
	.string "a battle?\p"
	.string "You'll need at least two POKéMON\n"
	.string "if you want to do that.$"

SixIsland_OutcastIsland_Text_GebIntro::
	.string "GEB: Big Sister, help!\n"
	.string "Please battle with me!$"

SixIsland_OutcastIsland_Text_GebDefeat::
	.string "GEB: Wow, Big Sister, this person's\n"
	.string "really good!$"

SixIsland_OutcastIsland_Text_GebPostBattle::
	.string "GEB: I'm hanging onto my sister\n"
	.string "because I can't touch the bottom.$"

SixIsland_OutcastIsland_Text_GebNotEnoughMons::
	.string "GEB: Please battle against me and\n"
	.string "my sister!\p"
	.string "…Oh, you don't have two POKéMON?$"


SixIsland_OutcastIsland_EventScript_HybridFossilGiver::
     lock
     faceplayer
     goto_if_set FLAG_HYBRID_FOSSILS_COMPLETE, SixIsland_OutcastIsland_EventScript_HybridComplete
     checkflag FLAG_HYBRID_FOSSILS_WAITING
     goto_if_eq VAR_RESULT, TRUE, SixIsland_OutcastIsland_EventScript_HybridComeBackLater

     goto_if_set FLAG_HYBRID_FOSSIL_STAGE_3, SixIsland_OutcastIsland_EventScript_GiveArctozolt
     goto_if_set FLAG_HYBRID_FOSSIL_STAGE_2, SixIsland_OutcastIsland_EventScript_GiveDracovish
     goto_if_set FLAG_HYBRID_FOSSIL_STAGE_1, SixIsland_OutcastIsland_EventScript_GiveArctovish
     goto SixIsland_OutcastIsland_EventScript_GiveDracozolt

SixIsland_OutcastIsland_EventScript_GiveDracozolt::
     bufferspeciesname STR_VAR_1, SPECIES_DRACOZOLT
     msgbox SixIsland_OutcastIsland_Text_HybridFossilGift
     givemon SPECIES_DRACOZOLT, 5
     goto_if_eq VAR_RESULT, 2, Common_EventScript_NoMoreRoomForPokemon
     setflag FLAG_HYBRID_FOSSIL_STAGE_1
     setflag FLAG_HYBRID_FOSSILS_WAITING
     release
     end

SixIsland_OutcastIsland_EventScript_GiveArctovish::
     bufferspeciesname STR_VAR_1, SPECIES_ARCTOVISH
     msgbox SixIsland_OutcastIsland_Text_HybridFossilGift
     givemon SPECIES_ARCTOVISH, 5
     goto_if_eq VAR_RESULT, 2, Common_EventScript_NoMoreRoomForPokemon
     setflag FLAG_HYBRID_FOSSIL_STAGE_2
     setflag FLAG_HYBRID_FOSSILS_WAITING
     release
     end

SixIsland_OutcastIsland_EventScript_GiveDracovish::
     bufferspeciesname STR_VAR_1, SPECIES_DRACOVISH
     msgbox SixIsland_OutcastIsland_Text_HybridFossilGift
     givemon SPECIES_DRACOVISH, 5
     goto_if_eq VAR_RESULT, 2, Common_EventScript_NoMoreRoomForPokemon
     setflag FLAG_HYBRID_FOSSIL_STAGE_3
     setflag FLAG_HYBRID_FOSSILS_WAITING
     release
     end

SixIsland_OutcastIsland_EventScript_GiveArctozolt::
     bufferspeciesname STR_VAR_1, SPECIES_ARCTOZOLT
     msgbox SixIsland_OutcastIsland_Text_HybridFossilGift
     givemon SPECIES_ARCTOZOLT, 5
     goto_if_eq VAR_RESULT, 2, Common_EventScript_NoMoreRoomForPokemon

     setflag FLAG_HYBRID_FOSSILS_COMPLETE
     setflag FLAG_HYBRID_FOSSILS_WAITING
     release
     end

SixIsland_OutcastIsland_EventScript_HybridComplete::
     msgbox SixIsland_OutcastIsland_Text_HybridComplete
     release
     end

SixIsland_OutcastIsland_EventScript_HybridComeBackLater::
     msgbox SixIsland_OutcastIsland_Text_HybridComeBackLater
     release
     end

SixIsland_OutcastIsland_Text_HybridFossilGift:
     .string "I've reconstructed an ancient\n"
     .string "Pokémon for you!\p"
     .string "Take this {STR_VAR_1}!$"

SixIsland_OutcastIsland_Text_HybridComeBackLater:
     .string "That's all I can reconstruct\n"
     .string "for now.\p"
     .string "Come back later!$"


SixIsland_OutcastIsland_Text_HybridComplete:
     .string "I've reconstructed every ancient\n"
     .string "Pokémon I could find!$"

@ TRAINER RED - Rotazione delle nove tabelle FireRed di Altering Cave.
@ Solo fossile esterno (LOCALID_SKIP_CAVE). VAR 0..8, poi torna a 0.
SixIsland_OutcastIsland_EventScript_AlteringCaveFossil::
    lock
    msgbox SixIsland_OutcastIsland_Text_AlteringCaveFossilAsk, MSGBOX_YESNO
    compare VAR_RESULT, NO
    goto_if_eq SixIsland_OutcastIsland_EventScript_AlteringCaveFossilEnd
    compare VAR_ALTERING_CAVE_WILD_SET, 8
    goto_if_ge SixIsland_OutcastIsland_EventScript_AlteringCaveFossilReset
    addvar VAR_ALTERING_CAVE_WILD_SET, 1
    goto SixIsland_OutcastIsland_EventScript_AlteringCaveFossilChanged

SixIsland_OutcastIsland_EventScript_AlteringCaveFossilReset::
    setvar VAR_ALTERING_CAVE_WILD_SET, 0

SixIsland_OutcastIsland_EventScript_AlteringCaveFossilChanged::
    msgbox SixIsland_OutcastIsland_Text_AlteringCaveFossilChanged, MSGBOX_DEFAULT

SixIsland_OutcastIsland_EventScript_AlteringCaveFossilEnd::
    release
    end

SixIsland_OutcastIsland_Text_AlteringCaveFossilAsk:
    .string "Rotate the ancient fossil?\nThe cave may change.$"

SixIsland_OutcastIsland_Text_AlteringCaveFossilChanged:
    .string "The fossil has turned!\nThe cave feels different...$"
