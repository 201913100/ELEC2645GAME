#include <stdio.h>
#include "soldiers.h"
#include "country.h"
// this is a matrix to show Restrained relationship between different uints
const int CounterMatrix[UNIT_TYPE_COUNT][UNIT_TYPE_COUNT] =
{
    // Spear Sword Archer Cavalry Militia Berber Moorish Knight Crossbow Handguner

    {  0,    0,    0,    20,    0,     10,    10,    20,      0,     10 }, // Spearmen

    {  0,    0,   20,     0,   10,      0,     0,   -10,     10,      0 }, // Swordsmen

    { 10,    0,    0,     0,   20,      0,     0,   -10,      0,    -10 }, // Archers

    {-20,   10,   20,     0,   20,     10,    20,   -10,    -10,     20 }, // Cavalry

    {  0,    0,  -10,   -20,    0,    -10,   -10,   -20,    -10,    -10 }, // Militia

    { 10,    0,   20,     0,   20,      0,    10,   -10,    -10,     10 }, // Berber

    {  0,   10,   20,     0,   10,      0,     0,   -10,      0,      0 }, // Moorish

    {-20,   10,   20,    10,   20,     10,    10,     0,     10,     20 }, // Knight

    { 10,   10,    0,    20,   10,     20,    10,    20,      0,     10 }, // Crossbowmen

    { 10,   20,   10,    20,   10,     10,    10,    20,     10,      0 }  // Handgunner
};

SoldierData SoldierList[SOLDIER_NUM] =
{
    // type,       cost, attack, defense, health

    {Spearmen,      50,    30,     60,     100},
    {Swordsmen,     60,    50,     45,     100},
    {Archers,       55,    45,     25,      80},
    {Cavalry,       90,    75,     40,     120},
    {Militia,       25,    20,     20,      70},

    // Special units

    {Berber,        85,    65,     35,     110},
    {Moorish,       80,    60,     35,     100},
    {Knight,       120,    90,     75,     150},
    {Crossbowmen,   85,    70,     40,      90},
    {Handgunner,   100,    85,     30,      90}
};

// check speical unit and refine some country to recruit some common uint
int is_soldier_allowed(Country country, unittype unit) {
    if (unit >= Spearmen && unit <= Militia) {
        if (country == POG && unit == Cavalry) return 0; 
        if (country == GRA && unit == Militia) return 0;
        if (country == ARG && unit == Militia) return 0;
        if (country == MAR && unit == Militia) return 0;
        if (country == CAS && unit == Cavalry) return 0; 
        if (country == GRA && unit == Cavalry) return 0;
          
        return 1; 
    }
    switch (country) {
        case CAS: 
            /* Handgunner is exclusive to Portugal, so Castile must not get it. */
            if (unit == Knight || unit == Crossbowmen) return 1;
            break;
        case ARG: 
            if (unit == Knight || unit == Crossbowmen) return 1;
            break;
        case POG: 
            if (unit == Crossbowmen || unit == Handgunner) return 1;
            break;
        case GRA:
            if (unit == Crossbowmen || unit == Moorish) return 1; 
            break;
        case MAR: 
            if (unit == Berber || unit == Moorish) return 1;
            break;
    }
    
    return 0; 
}