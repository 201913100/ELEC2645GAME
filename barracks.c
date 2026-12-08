#include <stdio.h>
#include "barracks.h"
#include "soldiers.h"
#include "recruit.h"
int inventory[UNIT_TYPE_COUNT] = {0};
//init barracks to store all soldier kind
void init_barracks(void) {
    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        inventory[i] = 0;
    }
}

// after recruiting 
void add_to_barracks(unittype type, int amount) {
    if (type >= 0 && type < UNIT_TYPE_COUNT) {
        inventory[type] += amount;
    }
}

// check the corresponding data of your soldier
int check_barracks(unittype type) {
    if (type >= 0 && type < UNIT_TYPE_COUNT) {
        return inventory[type];
    }
    return 0;
}

//after battling
void consume_barracks(unittype type, int amount) {
    if (type >= 0 && type < UNIT_TYPE_COUNT && inventory[type] >= amount) {
        inventory[type] -= amount;
    }
}

//to tell you thr number of your crops
void print_barracks(void) {
    printf("\n=== barrack count ===\n");
    int count=0;
    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        if (inventory[i] > 0) {
            printf("  %-12s x%d\n", get_unit_name_switch((unittype)i), inventory[i]);
            count++;
        }
    }
    if(count==0) {printf("Your army has been wiped out! Please recruit new units, my lord\n");}
    printf("====================\n");
}
