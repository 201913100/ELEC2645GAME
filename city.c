
#include <stdio.h>
#include "city.h"
#include "country.h"

// Initial configuration for all cities
// Each country has five cities

CityData CityList[CITY_NUM] =
{
    // ===== Castile =====
    // Capital
    {
        .city = Toledo,
        .country = CAS,
        .gold = 1000,
        .manpower = 1000
    },
    // Second city
    {
        .city = Burgos,
        .country = CAS,
        .gold = 800,
        .manpower = 1000
    },
    {
        .city = Sevilla,
        .country = CAS,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Corduba,
        .country = CAS,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Valladolid,
        .country = CAS,
        .gold = 500,
        .manpower = 500
    },

    // ===== Aragon =====
    {
        .city = Zaragoza,
        .country = ARG,
        .gold = 1000,
        .manpower = 1000
    },
    {
        .city = Barcelona,
        .country = ARG,
        .gold = 800,
        .manpower = 1000
    },
    {
        .city = Valencia,
        .country = ARG,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Huesca,
        .country = ARG,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Tarragona,
        .country = ARG,
        .gold = 500,
        .manpower = 500
    },

    // ===== Portugal =====
    {
        .city = Lisboa,
        .country = POG,
        .gold = 1000,
        .manpower = 1000
    },
    {
        .city = Coimbra,
        .country = POG,
        .gold = 800,
        .manpower = 1000
    },
    {
        .city = Porto,
        .country = POG,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Evora,
        .country = POG,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Santarem,
        .country = POG,
        .gold = 500,
        .manpower = 500
    },

    // ===== Granada =====
    {
        .city = Granada,
        .country = GRA,
        .gold = 1000,
        .manpower = 1000
    },
    {
        .city = Malaga,
        .country = GRA,
        .gold = 800,
        .manpower = 1000
    },
    {
        .city = Almeria,
        .country = GRA,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Guadix,
        .country = GRA,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Ronda,
        .country = GRA,
        .gold = 500,
        .manpower = 500
    },

    // ===== Marinid =====
    {
        .city = Fez,
        .country = MAR,
        .gold = 1000,
        .manpower = 1000
    },
    {
        .city = Marrakech,
        .country = MAR,
        .gold = 800,
        .manpower = 1000
    },
    {
        .city = Meknes,
        .country = MAR,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Taza,
        .country = MAR,
        .gold = 500,
        .manpower = 500
    },
    {
        .city = Sala,
        .country = MAR,
        .gold = 500,
        .manpower = 500
    }
};

#include "city.h"

const char *CityName[] = {
    // CAS
    "Toledo",
    "Burgos",
    "Sevilla",
    "Corduba",
    "Valladolid",

    // ARG
    "Zaragoza",
    "Barcelona",
    "Valencia",
    "Huesca",
    "Tarragona",

    // POG
    "Lisboa",
    "Coimbra",
    "Porto",
    "Evora",
    "Santarem",

    // GRA
    "Granada",
    "Malaga",
    "Almeria",
    "Guadix",
    "Ronda",

    // MAR
    "Fez",
    "Marrakech",
    "Meknes",
    "Taza",
    "Sala"
};