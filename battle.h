#ifndef BATTLE_H
#define BATTLE_H

#include "country.h"      /* CountryData, MAX_ARMY, COUNTRY_ENUM */
#include "soldiers.h"     /* unittype, UNIT_TYPE_COUNT */

/* An army: unit counts per type, with no map position. */
typedef struct {
    int count[UNIT_TYPE_COUNT];
} Army;

/* Outcome of one battle. */
typedef struct {
    int rounds;           /* rounds fought */
    int your_loss_units;  /* units you lost */
    int enemy_loss_units; /* units the enemy lost */
    int your_loss_gold;   /* gold value of your losses */
    int enemy_loss_gold;  /* gold value of the enemy's losses */
    int your_units_left;  /* units you have left */
    int enemy_units_left; /* units the enemy has left */
    int your_loss_by_type[UNIT_TYPE_COUNT];  /* losses by unit type */
    int enemy_loss_by_type[UNIT_TYPE_COUNT];
} BattleReport;

/* Barracks inventory <-> army */
void army_from_barracks(Army *a);
void army_to_barracks(const Army *a);

/* Build a random AI army within a budget. */
void army_random(Army *a, Country country, int budget_gold);

/* Statistics. attack / defence are returned through output pointers. */
void army_attack(const Army *a, int *out);
void army_defence(const Army *a, int *out);
int  army_health(const Army *a);
int  army_value(const Army *a);
int  army_units(const Army *a);

/* Battle: returns 1 = win, 0 = draw, -1 = loss. */
int  fight(Army *mine, Army *theirs, BattleReport *report);

/* Pick a random country from the opposing faction as this game's enemy. */
void    battle_init(Country player);
Country battle_enemy(void);

/* Same-faction countries cannot fight each other. */
int  can_attack(Country a, Country b);

/* Full flow: build armies -> fight -> write survivors back -> capture a city. */
int  do_battle(Country player);

/* Implemented in recruit.c */
const char *get_unit_name_switch(unittype u);

#endif
