#ifndef SOLDIERS_H
#define SOLDIERS_H
#define UNIT_TYPE_COUNT 10  
#define SOLDIER_NUM 10  
# include "country.h"   
    typedef enum{
    //common unit
        Spearmen =0,
        Swordsmen,
        Archers,
        Cavalry,
        Militia,
    // special unit
        Berber,
        Moorish,
        Knight,
        Crossbowmen,
        Handgunner
    }unittype;
    typedef struct{
        unittype type;
        int cost;
        int attack;
        int defense;
        int health;
    }SoldierData;
extern const int CounterMatrix[UNIT_TYPE_COUNT][UNIT_TYPE_COUNT];
extern SoldierData SoldierList[SOLDIER_NUM];
int is_soldier_allowed(Country country, unittype unit);
#endif