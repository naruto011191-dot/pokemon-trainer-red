// Trainer Red: audited Kanto routes only; source slots retain their levels.
// One candidate is selected once per local date, independent of the current hour.
// Overrides: Route12 Vileplume, Route13 Bellossom, Route15 Pidgeot, Route25 Butterfree.
static const struct KantoSwarmRoute sKantoSwarmRoutes[] =
{
    { MAP_GROUP(MAP_ROUTE1), MAP_NUM(MAP_ROUTE1),
        {
            { SPECIES_RATICATE, 4, 4 },
            { SPECIES_RATICATE, 4, 4 },
            { SPECIES_NOCTOWL, 4, 4 },
            { SPECIES_RATICATE, 4, 4 },
        }
    },
    { MAP_GROUP(MAP_ROUTE2), MAP_NUM(MAP_ROUTE2),
        {
            { SPECIES_BEEDRILL, 5, 5 },
            { SPECIES_BEEDRILL, 5, 5 },
            { SPECIES_BEEDRILL, 5, 5 },
            { SPECIES_BEEDRILL, 5, 5 },
        }
    },
    { MAP_GROUP(MAP_ROUTE3), MAP_NUM(MAP_ROUTE3),
        {
            { SPECIES_WIGGLYTUFF, 7, 7 },
            { SPECIES_WIGGLYTUFF, 7, 7 },
            { SPECIES_WIGGLYTUFF, 7, 7 },
            { SPECIES_WIGGLYTUFF, 7, 7 },
        }
    },
    { MAP_GROUP(MAP_ROUTE4), MAP_NUM(MAP_ROUTE4),
        {
            { SPECIES_GRAPPLOCT, 12, 12 },
            { SPECIES_ARBOK, 12, 12 },
            { SPECIES_VIKAVOLT, 12, 12 },
            { SPECIES_HELIOLISK, 12, 12 },
        }
    },
    { MAP_GROUP(MAP_ROUTE5), MAP_NUM(MAP_ROUTE5),
        {
            { SPECIES_PERSIAN, 16, 16 },
            { SPECIES_DRAPION, 16, 16 },
            { SPECIES_PERSIAN, 16, 16 },
            { SPECIES_PERSIAN, 16, 16 },
        }
    },
    { MAP_GROUP(MAP_ROUTE6), MAP_NUM(MAP_ROUTE6),
        {
            { SPECIES_PERSIAN, 16, 16 },
            { SPECIES_PERSIAN, 16, 16 },
            { SPECIES_PERSIAN, 16, 16 },
            { SPECIES_PERSIAN, 16, 16 },
        }
    },
    { MAP_GROUP(MAP_ROUTE7), MAP_NUM(MAP_ROUTE7),
        {
            { SPECIES_PERSIAN, 20, 20 },
            { SPECIES_PERSIAN, 20, 20 },
            { SPECIES_NINETALES, 17, 17 },
            { SPECIES_NINETALES, 17, 17 },
        }
    },
    { MAP_GROUP(MAP_ROUTE8), MAP_NUM(MAP_ROUTE8),
        {
            { SPECIES_ARCANINE, 18, 18 },
            { SPECIES_ARCANINE, 18, 18 },
            { SPECIES_ARCANINE, 18, 18 },
            { SPECIES_ARCANINE, 18, 18 },
        }
    },
    { MAP_GROUP(MAP_ROUTE9), MAP_NUM(MAP_ROUTE9),
        {
            { SPECIES_LINOONE, 14, 14 },
            { SPECIES_LINOONE, 14, 14 },
            { SPECIES_GRUMPIG, 13, 13 },
            { SPECIES_RATICATE, 14, 14 },
        }
    },
    { MAP_GROUP(MAP_ROUTE10), MAP_NUM(MAP_ROUTE10),
        {
            { SPECIES_ZEBSTRIKA, 17, 17 },
            { SPECIES_CRUSTLE, 17, 17 },
            { SPECIES_KINGAMBIT, 17, 17 },
            { SPECIES_ARBOK, 17, 17 },
        }
    },
    { MAP_GROUP(MAP_ROUTE11), MAP_NUM(MAP_ROUTE11),
        {
            { SPECIES_MANECTRIC, 15, 15 },
            { SPECIES_MANECTRIC, 15, 15 },
            { SPECIES_MANECTRIC, 15, 15 },
            { SPECIES_MANECTRIC, 15, 15 },
        }
    },
    { MAP_GROUP(MAP_ROUTE12), MAP_NUM(MAP_ROUTE12),
        {
            { SPECIES_VILEPLUME, 30, 30 },
            { SPECIES_VILEPLUME, 30, 30 },
            { SPECIES_VILEPLUME, 30, 30 },
            { SPECIES_VILEPLUME, 30, 30 },
        }
    },
    { MAP_GROUP(MAP_ROUTE13), MAP_NUM(MAP_ROUTE13),
        {
            { SPECIES_BELLOSSOM, 30, 30 },
            { SPECIES_BELLOSSOM, 30, 30 },
            { SPECIES_BELLOSSOM, 30, 30 },
            { SPECIES_BELLOSSOM, 30, 30 },
        }
    },
    { MAP_GROUP(MAP_ROUTE14), MAP_NUM(MAP_ROUTE14),
        {
            { SPECIES_PIDGEOT, 29, 29 },
            { SPECIES_PIDGEOT, 29, 29 },
            { SPECIES_PIDGEOT, 29, 29 },
            { SPECIES_PIDGEOT, 29, 29 },
        }
    },
    { MAP_GROUP(MAP_ROUTE15), MAP_NUM(MAP_ROUTE15),
        {
            { SPECIES_PIDGEOT, 30, 30 },
            { SPECIES_PIDGEOT, 30, 30 },
            { SPECIES_PIDGEOT, 30, 30 },
            { SPECIES_PIDGEOT, 30, 30 },
        }
    },
    { MAP_GROUP(MAP_ROUTE16), MAP_NUM(MAP_ROUTE16),
        {
            { SPECIES_WYRDEER, 23, 23 },
            { SPECIES_WYRDEER, 23, 23 },
            { SPECIES_WYRDEER, 23, 23 },
            { SPECIES_GLISCOR, 23, 23 },
        }
    },
    { MAP_GROUP(MAP_ROUTE17), MAP_NUM(MAP_ROUTE17),
        {
            { SPECIES_FARIGIRAF, 25, 25 },
            { SPECIES_FARIGIRAF, 25, 25 },
            { SPECIES_FARIGIRAF, 25, 25 },
            { SPECIES_MIENSHAO, 25, 25 },
        }
    },
    { MAP_GROUP(MAP_ROUTE18), MAP_NUM(MAP_ROUTE18),
        {
            { SPECIES_BRAVIARY, 27, 27 },
            { SPECIES_BRAVIARY, 27, 27 },
            { SPECIES_BRAVIARY, 27, 27 },
            { SPECIES_GARBODOR, 27, 27 },
        }
    },
    { MAP_GROUP(MAP_ROUTE22), MAP_NUM(MAP_ROUTE22),
        {
            { SPECIES_ANNIHILAPE, 5, 5 },
            { SPECIES_PIDGEOT, 10, 10 },
            { SPECIES_ANNIHILAPE, 5, 5 },
            { SPECIES_ANNIHILAPE, 5, 5 },
        }
    },
    { MAP_GROUP(MAP_ROUTE24), MAP_NUM(MAP_ROUTE24),
        {
            { SPECIES_ALAKAZAM, 12, 12 },
            { SPECIES_ALAKAZAM, 12, 12 },
            { SPECIES_ALAKAZAM, 12, 12 },
            { SPECIES_ALAKAZAM, 12, 12 },
        }
    },
    { MAP_GROUP(MAP_ROUTE25), MAP_NUM(MAP_ROUTE25),
        {
            { SPECIES_BUTTERFREE, 13, 13 },
            { SPECIES_BUTTERFREE, 13, 13 },
            { SPECIES_BUTTERFREE, 13, 13 },
            { SPECIES_BUTTERFREE, 13, 13 },
        }
    },
};
