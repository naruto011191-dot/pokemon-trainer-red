static const struct StarTowerFloor
{
    u16 trainerIds[2];
    u16 johtoGfx;
    u16 johtoPic;
    u8 johtoName[11];
    u8 kantoParty[PARTY_SIZE / 2];
    struct
    {
        u16 species;
        u16 moves[MAX_MON_MOVES];
    } johtoParty[PARTY_SIZE / 2];
    const u8 *speeches[2][TRAINER_TOWER_TEXT_AFTER + 1];
} sStarTowerFloors[] =
{
    {
        .trainerIds = {TRAINER_LEADER_BROCK, TRAINER_JOHTO_LEADER_FALKNER},
        .johtoGfx = OBJ_EVENT_GFX_FALKNER,
        .johtoPic = TRAINER_PIC_LEADER_FALKNER,
        .johtoName = _("FALKNER"),
        .kantoParty = {0, 4, 5},
        .johtoParty =
        {
            {SPECIES_NOCTOWL, {MOVE_AIR_SLASH, MOVE_PSYCHIC, MOVE_ROOST, MOVE_HYPNOSIS}},
            {SPECIES_SKARMORY, {MOVE_SPIKES, MOVE_DRILL_PECK, MOVE_ROOST, MOVE_IRON_DEFENSE}},
            {SPECIES_PIDGEOT, {MOVE_HURRICANE, MOVE_AIR_SLASH, MOVE_HEAT_WAVE, MOVE_ROOST}},
        },
        .speeches =
        {
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("My rocks can hold this floor!"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("We held our ground!"),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You broke through my team!"),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Stay steady on the stairs."),
            },
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("And my birds own the air!"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("We swept right past you!"),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You grounded my birds!"),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Keep your eyes up as you climb."),
            },
        },
    },
    {
        .trainerIds = {TRAINER_LEADER_MISTY, TRAINER_JOHTO_LEADER_BUGSY},
        .johtoGfx = OBJ_EVENT_GFX_BUGSY,
        .johtoPic = TRAINER_PIC_LEADER_BUGSY,
        .johtoName = _("BUGSY"),
        .kantoParty = {0, 2, 5},
        .johtoParty =
        {
            {SPECIES_ARIADOS, {MOVE_MEGAHORN, MOVE_SUCKER_PUNCH, MOVE_TOXIC_SPIKES, MOVE_POISON_JAB}},
            {SPECIES_HERACROSS, {MOVE_MEGAHORN, MOVE_CLOSE_COMBAT, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE}},
            {SPECIES_SCIZOR, {MOVE_BULLET_PUNCH, MOVE_X_SCISSOR, MOVE_SWORDS_DANCE, MOVE_ROOST}},
        },
        .speeches =
        {
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("Get ready to make a splash!"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("The current was on our side!"),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You outswam my team!"),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("The next floor is all yours."),
            },
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("Watch how my bugs back her up!"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("Our timing was just right!"),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("That was worth taking notes on!"),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Study the next pair carefully."),
            },
        },
    },
    {
        .trainerIds = {TRAINER_LEADER_LT_SURGE, TRAINER_JOHTO_LEADER_WHITNEY},
        .johtoGfx = OBJ_EVENT_GFX_WHITNEY,
        .johtoPic = TRAINER_PIC_LEADER_WHITNEY,
        .johtoName = _("WHITNEY"),
        .kantoParty = {0, 1, 5},
        .johtoParty =
        {
            {SPECIES_KANGASKHAN, {MOVE_FAKE_OUT, MOVE_RETURN, MOVE_HIGH_HORSEPOWER, MOVE_SUCKER_PUNCH}},
            {SPECIES_CLEFABLE, {MOVE_MOONBLAST, MOVE_THUNDERBOLT, MOVE_ICE_BEAM, MOVE_SOFT_BOILED}},
            {SPECIES_MILTANK, {MOVE_BODY_SLAM, MOVE_MILK_DRINK, MOVE_STOMPING_TANTRUM, MOVE_HEAL_BELL}},
        },
        .speeches =
        {
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("All right, kid!\nLet's see how you handle us!"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("That's how we run a drill!"),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You shut down my offense!"),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Move out! Keep that pace up."),
            },
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("My Miltank is ready, too!"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("See? Cute can be tough!"),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("Even Miltank couldn't stop you!"),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Go on! I'll cheer you on."),
            },
        },
    },
    {
        .trainerIds = {TRAINER_LEADER_ERIKA, TRAINER_JOHTO_LEADER_MORTY},
        .johtoGfx = OBJ_EVENT_GFX_MORTY,
        .johtoPic = TRAINER_PIC_LEADER_MORTY,
        .johtoName = _("MORTY"),
        .kantoParty = {0, 2, 3},
        .johtoParty =
        {
            {SPECIES_SABLEYE, {MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_RECOVER, MOVE_TAUNT}},
            {SPECIES_MISDREAVUS, {MOVE_SHADOW_BALL, MOVE_CONFUSE_RAY, MOVE_DESTINY_BOND, MOVE_THUNDERBOLT}},
            {SPECIES_GENGAR, {MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT}},
        },
        .speeches =
        {
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("Let's see how our teams\ngrow together."),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("We found room to bloom."),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("Your team gave ours no room."),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Take a breath before you climb."),
            },
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("My ghosts will make sure\nyou stay on your toes."),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("The shadows were on our side."),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You kept your nerve out there."),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("You have a clear path upward."),
            },
        },
    },
    {
        .trainerIds = {TRAINER_LEADER_KOGA, TRAINER_JOHTO_LEADER_CHUCK},
        .johtoGfx = OBJ_EVENT_GFX_CHUCK,
        .johtoPic = TRAINER_PIC_LEADER_CHUCK,
        .johtoName = _("CHUCK"),
        .kantoParty = {1, 2, 5},
        .johtoParty =
        {
            {SPECIES_HITMONTOP, {MOVE_TRIPLE_KICK, MOVE_MACH_PUNCH, MOVE_SUCKER_PUNCH, MOVE_RAPID_SPIN}},
            {SPECIES_PRIMEAPE, {MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_ICE_PUNCH, MOVE_STONE_EDGE}},
            {SPECIES_MACHAMP, {MOVE_DYNAMIC_PUNCH, MOVE_STONE_EDGE, MOVE_ICE_PUNCH, MOVE_BULK_UP}},
        },
        .speeches =
        {
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("Find an opening in our guard."),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("You missed your opening."),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You read our movements well."),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Keep your guard up upstairs."),
            },
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("And don't flinch when I strike!"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("That's the payoff for training!"),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("Now that was a good workout!"),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Show the next pair that spirit!"),
            },
        },
    },
    {
        .trainerIds = {TRAINER_LEADER_SABRINA, TRAINER_JOHTO_LEADER_JASMINE},
        .johtoGfx = OBJ_EVENT_GFX_JASMINE,
        .johtoPic = TRAINER_PIC_LEADER_JASMINE,
        .johtoName = _("JASMINE"),
        .kantoParty = {0, 1, 5},
        .johtoParty =
        {
            {SPECIES_MAGNETON, {MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE}},
            {SPECIES_METAGROSS, {MOVE_METEOR_MASH, MOVE_HIGH_HORSEPOWER, MOVE_ZEN_HEADBUTT, MOVE_BULLET_PUNCH}},
            {SPECIES_STEELIX, {MOVE_IRON_TAIL, MOVE_HIGH_HORSEPOWER, MOVE_STONE_EDGE, MOVE_DRAGON_TAIL}},
        },
        .speeches =
        {
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("I've been waiting for you.\nShall we begin?"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("The battle went as I expected."),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("That surprised me."),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("I wonder how far you'll go."),
            },
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("My steel team is ready\nto stand beside Sabrina."),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("We kept our formation."),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You found a crack in our defense."),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Good luck on the next floor."),
            },
        },
    },
    {
        .trainerIds = {TRAINER_LEADER_BLAINE, TRAINER_JOHTO_LEADER_PRYCE},
        .johtoGfx = OBJ_EVENT_GFX_PRYCE,
        .johtoPic = TRAINER_PIC_LEADER_PRYCE,
        .johtoName = _("PRYCE"),
        .kantoParty = {1, 3, 5},
        .johtoParty =
        {
            {SPECIES_DEWGONG, {MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_REST, MOVE_SLEEP_TALK}},
            {SPECIES_CLOYSTER, {MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_SHELL_SMASH, MOVE_HYDRO_PUMP}},
            {SPECIES_WALREIN, {MOVE_ICE_BEAM, MOVE_HYDRO_PUMP, MOVE_BLIZZARD, MOVE_BODY_SLAM}},
        },
        .speeches =
        {
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("Here's a riddle! What happens\nwhen fire and ice team up?"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("Now you know the answer!"),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("Ha! You solved my riddle!"),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("One more pair awaits upstairs."),
            },
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("Let's see if you can stand\nthe sudden change in weather."),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("Experience carried us through."),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You adapted better than we did."),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Keep your composure upstairs."),
            },
        },
    },
    {
        .trainerIds = {TRAINER_BLUE_VIRIDIAN_SQUIRTLE, TRAINER_JOHTO_LEADER_CLAIR},
        .johtoGfx = OBJ_EVENT_GFX_CLAIR,
        .johtoPic = TRAINER_PIC_LEADER_CLAIR,
        .johtoName = _("CLAIR"),
        .kantoParty = {0, 2, 5},
        .johtoParty =
        {
            {SPECIES_ALTARIA, {MOVE_DRAGON_PULSE, MOVE_MOONBLAST, MOVE_FLAMETHROWER, MOVE_ROOST}},
            {SPECIES_DRAGONITE, {MOVE_DRAGON_DANCE, MOVE_OUTRAGE, MOVE_HIGH_HORSEPOWER, MOVE_FIRE_PUNCH}},
            {SPECIES_KINGDRA, {MOVE_DRACO_METEOR, MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_RAIN_DANCE}},
        },
        .speeches =
        {
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("You took your time getting here!\nReady for the last pair?"),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("Guess I've still got the edge!"),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You've come a long way."),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("Go on. The roof is yours."),
            },
            {
                [TRAINER_TOWER_TEXT_INTRO] = (const u8[]) _("You'll have to get through\nmy dragons to reach the roof."),
                [TRAINER_TOWER_TEXT_PLAYER_LOST] = (const u8[]) _("My dragons held the line."),
                [TRAINER_TOWER_TEXT_PLAYER_WON] = (const u8[]) _("You earned that victory."),
                [TRAINER_TOWER_TEXT_AFTER] = (const u8[]) _("You've earned the right to pass."),
            },
        },
    },
};

STATIC_ASSERT(ARRAY_COUNT(sStarTowerFloors) == MAX_TRAINER_TOWER_FLOORS, StarTowerFloorCount);
