#include <stdio.h>
#include "country.h"
#include "city.h"

/* Christian kingdoms: Castile, Aragon, Portugal.
 * Muslim kingdoms:    Granada, Marinid. */
Faction get_faction(Country country)
{
    switch (country)
    {
    case CAS:
    case ARG:
    case POG:
        return CHRISTIAN;
    default:
        return MUSLIM;
    }
}

static const char *const CountryName[COUNTRY_ENUM] =
{
    "CASTILE", "ARAGON", "PORTUGAL", "GRANADA", "MARINID"
};

const char *get_country_name(Country country)
{
    if ((int)country < 0 || (int)country >= COUNTRY_ENUM)
    {
        return "UNKNOWN";
    }

    return CountryName[country];
}

CountryData CountryList[COUNTRY_ENUM] = {
    // ====== Castile (CAS) ======
    {
        .country = CAS,
        .gold = 3000,
        .manpower = 1000,
        .city = {Toledo, Burgos, Sevilla, Corduba, Valladolid},
        .citynum = 5,
        .armySize = 0 
    }, 

    // ====== Aragon (ARG) ======
    {
        .country = ARG,
        .gold = 3000,
        .manpower = 1000,
        .city = {Zaragoza, Barcelona, Valencia, Huesca, Tarragona},
        .citynum = 5,
        .armySize = 0 
    },

    // ====== Portugal (POG) ======
    {
        .country = POG,
        .gold = 3000,
        .manpower = 1000,
        .city = {Lisboa, Coimbra, Porto, Evora, Santarem},
        .citynum = 5,
        .armySize = 0 
    },

    // ====== Granada (GRA) ======
    {
        .country = GRA,
        .gold = 3000,
        .manpower = 1000,
        .city = {Granada, Malaga, Almeria, Guadix, Ronda},
        .citynum = 5,
        .armySize = 0 
    },

    // ====== Marinid (MAR) ======
    {
        .country = MAR,
        .gold = 3000,
        .manpower = 1000,
        .city = {Fez, Marrakech, Meknes, Taza, Sala},
        .citynum = 5,
        .armySize = 0 
    }
};