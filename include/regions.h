#ifndef GUARD_REGIONS_H
#define GUARD_REGIONS_H

#include "global.h"
#include "constants/regions.h"

enum KantoSubRegion GetKantoSubregion(u32 mapSecId);

static inline enum Region GetRegionForSectionId(u32 sectionId)
{
    if (sectionId >= KANTO_MAPSEC_START && sectionId < MAPSEC_SPECIAL_AREA)
        return REGION_KANTO;
    // Johto ha ID non contigui; elenco esplicito derivato dal layout di PKMN-World.
    if (
        sectionId == MAPSEC_MT_MORTAR ||
        sectionId == MAPSEC_SAFARI_ZONE_GATE ||
        sectionId == MAPSEC_UNION_CAVE ||
        sectionId == MAPSEC_TRAINER_HILL ||
        sectionId == MAPSEC_OLIVINE_CITY ||
        sectionId == MAPSEC_ROUTE_39 ||
        sectionId == MAPSEC_ROUTE_38 ||
        sectionId == MAPSEC_ROUTE_40 ||
        sectionId == MAPSEC_ECRUTEAK_CITY ||
        sectionId == MAPSEC_ROUTE_41 ||
        sectionId == MAPSEC_CIANWOOD_CITY ||
        sectionId == MAPSEC_ROUTE_36 ||
        sectionId == MAPSEC_ROUTE_37 ||
        sectionId == MAPSEC_ROUTE_42 ||
        sectionId == MAPSEC_CHERRYGROVE_CITY ||
        sectionId == MAPSEC_GOLDENROD_CITY ||
        sectionId == MAPSEC_LAKE_OF_RAGE ||
        sectionId == MAPSEC_NEW_BARK_TOWN ||
        sectionId == MAPSEC_ROUTE_29 ||
        sectionId == MAPSEC_ROUTE_30 ||
        sectionId == MAPSEC_ROUTE_31 ||
        sectionId == MAPSEC_ROUTE_32 ||
        sectionId == MAPSEC_ROUTE_34 ||
        sectionId == MAPSEC_ROUTE_35 ||
        sectionId == MAPSEC_ROUTE_43 ||
        sectionId == MAPSEC_ROUTE_44 ||
        sectionId == MAPSEC_VIOLET_CITY ||
        sectionId == MAPSEC_AZALEA_TOWN ||
        sectionId == MAPSEC_BLACKTHORN_CITY ||
        sectionId == MAPSEC_DRAGONS_DEN ||
        sectionId == MAPSEC_ICE_PATH ||
        sectionId == MAPSEC_ILEX_FOREST ||
        sectionId == MAPSEC_ROUTE_33 ||
        sectionId == MAPSEC_ROUTE_45 ||
        sectionId == MAPSEC_ROUTE_46 ||
        sectionId == MAPSEC_SLOWPOKE_WELL ||
        sectionId == MAPSEC_CLIFF_CAVE ||
        sectionId == MAPSEC_DARK_CAVE ||
        sectionId == MAPSEC_MAHOGANY_TOWN ||
        sectionId == MAPSEC_MT_SILVER ||
        sectionId == MAPSEC_NATIONAL_PARK ||
        sectionId == MAPSEC_ROUTE_26 ||
        sectionId == MAPSEC_ROUTE_27 ||
        sectionId == MAPSEC_ROUTE_28 ||
        sectionId == MAPSEC_ROUTE_47 ||
        sectionId == MAPSEC_ROUTE_48 ||
        sectionId == MAPSEC_RUINS_OF_ALPH ||
        sectionId == MAPSEC_WHIRL_ISLANDS ||
        sectionId == MAPSEC_TOHJO_FALLS ||
        sectionId == MAPSEC_JOHTO_VICTORY_ROAD
    )
        return REGION_JOHTO;
    return REGION_HOENN;
}

static inline enum Region GetCurrentRegion(void)
{
    return GetRegionForSectionId(gMapHeader.regionMapSectionId);
}

#endif // GUARD_REGIONS_H
