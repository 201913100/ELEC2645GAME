#include <stdio.h>

#include "old_version.h"
#include "barracks.h"
#include "input.h"

/* ==================================================================
 * ARCHIVED PROTOTYPE - map-based unit deployment.
 * See the banner in old_version.h. This file is not compiled: it is
 * absent from APP_SOURCES and nothing calls it.
 * ================================================================== */

MapCell Board[MAP_SIZE][MAP_SIZE];

void init_map(void) {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            Board[y][x].owner = EMPTY;
            Board[y][x].unit  = Spearmen;
        }
    }
}

/* One letter per country, '.' for an empty tile. */
static char owner_glyph(int owner) {
    switch (owner) {
        case CAS: return 'C';
        case ARG: return 'A';
        case POG: return 'P';
        case GRA: return 'G';
        case MAR: return 'M';
        default:  return '.';
    }
}

void print_map(void) {
    printf("\n     ");
    for (int x = 0; x < MAP_SIZE; x++) {
        printf("%d ", x);
    }
    printf("\n");

    for (int y = 0; y < MAP_SIZE; y++) {
        printf(" %d   ", y);
        for (int x = 0; x < MAP_SIZE; x++) {
            printf("%c ", owner_glyph(Board[y][x].owner));
        }
        printf("\n");
    }

    printf("\n     C=CASTILE A=ARAGON P=PORTUGAL G=GRANADA M=MARINID\n");
}

/* Single write path onto the board. Returns PLACE_OK, PLACE_BOUNDS or
 * PLACE_OCCUPIED so the caller can report the exact failure. */
int place_unit(int owner, unittype type, int row, int col) {
    if (row < 0 || row >= MAP_SIZE || col < 0 || col >= MAP_SIZE) {
        return PLACE_BOUNDS;
    }
    if (Board[row][col].owner != EMPTY) {
        return PLACE_OCCUPIED;
    }

    Board[row][col].owner = owner;
    Board[row][col].unit  = type;

    return PLACE_OK;
}

/* Take one unit from the barracks and place it on the board.
 * Returns 1 to continue deploying, 0 when the player finishes. */
int place_unit_interactive(CountryData *player) {
    int unit_id   = 0;
    int row       = 0;
    int col       = 0;
    int available = 0;
    int placed;

    if (player == NULL) {
        return 0;
    }

    printf("\n--- Barracks (army %d/%d) ---\n", player->armySize, MAX_ARMY);

    /* Only list the unit types actually held. */
    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        int held = check_barracks((unittype)i);
        if (held > 0) {
            printf("[%d] %-12s x%-3d  atk %3d  def %3d\n",
                   i, get_unit_name_switch((unittype)i), held,
                   SoldierList[i].attack, SoldierList[i].defense);
            available++;
        }
    }

    if (available == 0) {
        printf("Your barracks are empty - recruit some units first.\n");
        return 0;
    }

    printf("-----------------------------\n");

    if (!read_integer("Unit ID (-1 to finish): ", &unit_id)) {
        printf("Invalid input!\n");
        return 1;
    }

    if (unit_id == -1) {
        printf("Deployment finished.\n");
        return 0;
    }

    if (unit_id < 0 || unit_id >= UNIT_TYPE_COUNT) {
        printf("Error: unit id out of range.\n");
        return 1;
    }

    if (check_barracks((unittype)unit_id) <= 0) {
        printf("Error: no %s in barracks.\n",
               get_unit_name_switch((unittype)unit_id));
        return 1;
    }

    if (!read_integer("Row (0-7): ", &row) ||
        !read_integer("Col (0-7): ", &col)) {
        printf("Invalid coordinates!\n");
        return 1;
    }

    placed = place_unit((int)player->country, (unittype)unit_id, row, col);

    if (placed == PLACE_BOUNDS) {
        printf("Error: out of bounds (0-%d).\n", MAP_SIZE - 1);
        return 1;
    }
    if (placed == PLACE_OCCUPIED) {
        printf("Error: cell (%d,%d) already occupied.\n", row, col);
        return 1;
    }

    /* Stock is only spent once the placement has succeeded. */
    consume_barracks((unittype)unit_id, 1);

    printf("Placed %s at (%d,%d). %d left in barracks.\n",
           get_unit_name_switch((unittype)unit_id), row, col,
           check_barracks((unittype)unit_id));

    print_map();
    return 1;
}

/* Deployment screen: draw the board, then keep placing until -1. */
int deploy_units(CountryData *player) {
    if (player == NULL) {
        return 0;
    }

    printf("\n=== DEPLOY ARMY ===\n");
    print_map();

    while (place_unit_interactive(player) == 1) {
        /* keep deploying */
    }

    return 0;
}
