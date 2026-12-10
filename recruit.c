#include <stdio.h>
#include "recruit.h"
#include "barracks.h"
#include "input.h"

const char *get_unit_name_switch(unittype type) {
    switch (type) {
        case Spearmen:    return "Spearmen";
        case Swordsmen:   return "Swordsmen";
        case Archers:     return "Archers";
        case Cavalry:     return "Cavalry";
        case Militia:     return "Militia";
        case Berber:      return "Berber";
        case Moorish:     return "Moorish";
        case Knight:      return "Knight";
        case Crossbowmen: return "Crossbowmen";
        case Handgunner:  return "Handgunner";
        default:          return "Unknown";
    }
}

void start_recruiting(CountryData *player) {
    int choice = 0;
    int count  = 0;

    if (player == NULL) {
        return;
    }

    printf("\n===recruit (gold: %d, army: %d/%d) ===\n",
           player->gold, player->armySize, MAX_ARMY);
    printf("Your speicial unit:");
    if (player->country == CAS) printf("Knight、Crossbowmen\n");
    else if (player->country == ARG) printf("Knight、Crossbowmen\n");
    else if (player->country == POG) printf("Crossbowmen、Handgunner\n");
    else if (player->country == GRA) printf("Crossbowmen、Moorish infantry\n");
    else if (player->country == MAR) printf("Berber Cavalry、Moorish infantry\n");

    while (1) {
        printf("RECRUIT YOUR SOLDIERS\n:\n");
        for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
            if (is_soldier_allowed(player->country, (unittype)i)) {
                printf("[%d]  %-12s cost %3d   you have %d\n",
                       i, get_unit_name_switch((unittype)i),
                       SoldierList[i].cost, check_barracks((unittype)i));
            }
        }

        if (!read_integer("please type the ID you wanna recruit (-1 close this page ): ",
                          &choice)) {
            printf("error: invalid input!\n");
            continue;
        }

        if (choice == -1) break;

        //check the ID
        if (choice < 0 || choice >= UNIT_TYPE_COUNT) {
            printf("error: invalid ID!\n");
            continue;
        }

        // --- check the whether the unit can you recruit ---
        if (!is_soldier_allowed(player->country, (unittype)choice)) {
            printf("ERROR:you cannot recruit this kind of soldiers!\n");
            continue;
        }

        if (!read_integer("please type the number you want to recruit: ", &count)) {
            printf("error: invalid input!\n");
            continue;
        }

        if (count <= 0) {
            printf("ERROR:number must bigger than 0\n");
            continue;
        }

        if (player->armySize + count > MAX_ARMY) {
            printf("ERROR:army limit is %d, you already have %d.\n",
                   MAX_ARMY, player->armySize);
            continue;
        }

        int total_cost = SoldierList[choice].cost * count;
        if (player->gold >= total_cost) {
            player->gold -= total_cost;
            player->armySize += count;
            add_to_barracks((unittype)choice, count);
            printf("recruit succssful!spend %d , %d golds are aviliable\n",
                   total_cost, player->gold);
        } else {
            printf("ERROR:short of %d golds,you only have %d.\n",
                   total_cost, player->gold);
        }
    }
}
