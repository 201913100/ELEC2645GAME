#ifndef BARRACKS_H
#define BARRACKS_H

#include "soldiers.h"
void init_barracks(void);
void add_to_barracks(unittype type, int amount);
int check_barracks(unittype type);
void consume_barracks(unittype type, int amount);
void print_barracks(void);
extern int inventory[UNIT_TYPE_COUNT];
#endif