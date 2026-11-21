#if IS_FRLG
static const struct CityMapEntry sPokenavCityMaps[] =
{
    { .mapSecId = MAPSEC_PALLET_TOWN, .index = 0, .tilemap = gPokenavCityMap_PalletTown_0 },
    { .mapSecId = MAPSEC_VIRIDIAN_CITY, .index = 0, .tilemap = gPokenavCityMap_Viridian_0 },
    { .mapSecId = MAPSEC_PEWTER_CITY, .index = 0, .tilemap = gPokenavCityMap_Pewter_0 },
    { .mapSecId = MAPSEC_CERULEAN_CITY, .index = 0, .tilemap = gPokenavCityMap_Cerulean_0 },
    { .mapSecId = MAPSEC_VERMILION_CITY, .index = 0, .tilemap = gPokenavCityMap_Vermilion_0 },
    { .mapSecId = MAPSEC_LAVENDER_TOWN, .index = 0, .tilemap = gPokenavCityMap_LavenderTown_0 },
    { .mapSecId = MAPSEC_CELADON_CITY, .index = 0, .tilemap = gPokenavCityMap_Celadon_0 },
    { .mapSecId = MAPSEC_SAFFRON_CITY, .index = 0, .tilemap = gPokenavCityMap_Saffron_0 },
    { .mapSecId = MAPSEC_FUCHSIA_CITY, .index = 0, .tilemap = gPokenavCityMap_Fuchsia_0 },
    { .mapSecId = MAPSEC_CINNABAR_ISLAND, .index = 0, .tilemap = gPokenavCityMap_Cinnabar_0 },
    { .mapSecId = MAPSEC_INDIGO_PLATEAU, .index = 0, .tilemap = gPokenavCityMap_Indigo_0 },
    { .mapSecId = MAPSEC_ONE_ISLAND, .index = 0, .tilemap = gPokenavCityMap_OneIsland_0 },
    { .mapSecId = MAPSEC_TWO_ISLAND, .index = 0, .tilemap = gPokenavCityMap_TwoIsland_0 },
    { .mapSecId = MAPSEC_THREE_ISLAND, .index = 0, .tilemap = gPokenavCityMap_ThreeIsland_0 },
    { .mapSecId = MAPSEC_FOUR_ISLAND, .index = 0, .tilemap = gPokenavCityMap_FourIsland_0 },
    { .mapSecId = MAPSEC_FIVE_ISLAND, .index = 0, .tilemap = gPokenavCityMap_FiveIsland_0 },
    { .mapSecId = MAPSEC_SIX_ISLAND, .index = 0, .tilemap = gPokenavCityMap_SixIsland_0 },
    { .mapSecId = MAPSEC_SEVEN_ISLAND, .index = 0, .tilemap = gPokenavCityMap_SevenIsland_0 },
    { .mapSecId = MAPSEC_ROUTE_4, .index = 0, .tilemap = gPokenavCityMap_Route4_0 },
    { .mapSecId = MAPSEC_ROUTE_10, .index = 0, .tilemap = gPokenavCityMap_Route10_0 },
};
#else

static const struct CityMapEntry sPokenavCityMaps[] =
{
    {
        .mapSecId = MAPSEC_LITTLEROOT_TOWN,
        .index = 0,
        .tilemap = gPokenavCityMap_Littleroot_0,
    },
    {
        .mapSecId = MAPSEC_OLDALE_TOWN,
        .index = 0,
        .tilemap = gPokenavCityMap_Oldale_0,
    },
    {
        .mapSecId = MAPSEC_DEWFORD_TOWN,
        .index = 0,
        .tilemap = gPokenavCityMap_Dewford_0,
    },
    {
        .mapSecId = MAPSEC_LAVARIDGE_TOWN,
        .index = 0,
        .tilemap = gPokenavCityMap_Lavaridge_0,
    },
    {
        .mapSecId = MAPSEC_FALLARBOR_TOWN,
        .index = 0,
        .tilemap = gPokenavCityMap_Fallarbor_0,
    },
    {
        .mapSecId = MAPSEC_VERDANTURF_TOWN,
        .index = 0,
        .tilemap = gPokenavCityMap_Verdanturf_0,
    },
    {
        .mapSecId = MAPSEC_PACIFIDLOG_TOWN,
        .index = 0,
        .tilemap = gPokenavCityMap_Pacifidlog_0,
    },
    {
        .mapSecId = MAPSEC_PETALBURG_CITY,
        .index = 0,
        .tilemap = gPokenavCityMap_Petalburg_0,
    },
    {
        .mapSecId = MAPSEC_SLATEPORT_CITY,
        .index = 0,
        .tilemap = gPokenavCityMap_Slateport_0,
    },
    {
        .mapSecId = MAPSEC_SLATEPORT_CITY,
        .index = 1,
        .tilemap = gPokenavCityMap_Slateport_1,
    },
    {
        .mapSecId = MAPSEC_MAUVILLE_CITY,
        .index = 0,
        .tilemap = gPokenavCityMap_Mauville_0,
    },
    {
        .mapSecId = MAPSEC_MAUVILLE_CITY,
        .index = 1,
        .tilemap = gPokenavCityMap_Mauville_1,
    },
    {
        .mapSecId = MAPSEC_RUSTBORO_CITY,
        .index = 0,
        .tilemap = gPokenavCityMap_Rustboro_0,
    },
    {
        .mapSecId = MAPSEC_RUSTBORO_CITY,
        .index = 1,
        .tilemap = gPokenavCityMap_Rustboro_1,
    },
    {
        .mapSecId = MAPSEC_FORTREE_CITY,
        .index = 0,
        .tilemap = gPokenavCityMap_Fortree_0,
    },
    {
        .mapSecId = MAPSEC_LILYCOVE_CITY,
        .index = 0,
        .tilemap = gPokenavCityMap_Lilycove_0,
    },
    {
        .mapSecId = MAPSEC_LILYCOVE_CITY,
        .index = 1,
        .tilemap = gPokenavCityMap_Lilycove_1,
    },
    {
        .mapSecId = MAPSEC_MOSSDEEP_CITY,
        .index = 0,
        .tilemap = gPokenavCityMap_Mossdeep_0,
    },
    {
        .mapSecId = MAPSEC_MOSSDEEP_CITY,
        .index = 1,
        .tilemap = gPokenavCityMap_Mossdeep_1,
    },
    {
        .mapSecId = MAPSEC_SOOTOPOLIS_CITY,
        .index = 0,
        .tilemap = gPokenavCityMap_Sootopolis_0,
    },
    {
        .mapSecId = MAPSEC_EVER_GRANDE_CITY,
        .index = 0,
        .tilemap = gPokenavCityMap_EverGrande_0,
    },
    {
        .mapSecId = MAPSEC_EVER_GRANDE_CITY,
        .index = 1,
        .tilemap = gPokenavCityMap_EverGrande_1,
    },
};

#endif

static const struct CityMapEntry sPokenavJohtoCityMaps[] =
{
    { .mapSecId = MAPSEC_LAKE_OF_RAGE, .index = 0, .tilemap = gPokenavCityMap_LakeOfRage_0 },
    { .mapSecId = MAPSEC_ECRUTEAK_CITY, .index = 0, .tilemap = gPokenavCityMap_EcruteakCity_0 },
    { .mapSecId = MAPSEC_MAHOGANY_TOWN, .index = 0, .tilemap = gPokenavCityMap_MahoganyTown_0 },
    { .mapSecId = MAPSEC_BLACKTHORN_CITY, .index = 0, .tilemap = gPokenavCityMap_BlackthornCity_0 },
    { .mapSecId = MAPSEC_OLIVINE_CITY, .index = 0, .tilemap = gPokenavCityMap_OlivineCity_0 },
    { .mapSecId = MAPSEC_VIOLET_CITY, .index = 0, .tilemap = gPokenavCityMap_VioletCity_0 },
    { .mapSecId = MAPSEC_MT_SILVER, .index = 0, .tilemap = gPokenavCityMap_MtSilver_0 },
    { .mapSecId = MAPSEC_GOLDENROD_CITY, .index = 0, .tilemap = gPokenavCityMap_GoldenrodCity_0 },
    { .mapSecId = MAPSEC_GOLDENROD_CITY, .index = 1, .tilemap = gPokenavCityMap_GoldenrodCity_1 },
    { .mapSecId = MAPSEC_CHERRYGROVE_CITY, .index = 0, .tilemap = gPokenavCityMap_CherrygroveCity_0 },
    { .mapSecId = MAPSEC_NEW_BARK_TOWN, .index = 0, .tilemap = gPokenavCityMap_NewBarkTown_0 },
    { .mapSecId = MAPSEC_CIANWOOD_CITY, .index = 0, .tilemap = gPokenavCityMap_CianwoodCity_0 },
    { .mapSecId = MAPSEC_AZALEA_TOWN, .index = 0, .tilemap = gPokenavCityMap_AzaleaTown_0 },
    { .mapSecId = MAPSEC_SAFARI_ZONE_GATE, .index = 0, .tilemap = gPokenavCityMap_HiddenForest_0 },
    { .mapSecId = MAPSEC_ROUTE_26, .index = 0, .tilemap = gPokenavCityMap_Route26North_0 },
};
