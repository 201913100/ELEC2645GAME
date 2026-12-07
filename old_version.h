#ifndef OLD_VERSION_H
#define OLD_VERSION_H

/* ==================================================================
 * ARCHIVED PROTOTYPE - map-based unit deployment (December 2026)
 *
 * This module is NOT part of the build: it is absent from APP_SOURCES
 * in the Makefile. It is kept in the repository as a record of the
 * deployment stage described in Development Diary 3, before combat was
 * replaced by a computed engagement (battle.c).
 *
 * It is not referenced by any file that is actually compiled.
 * ================================================================== */

#include "country.h"      /* CountryData, MAX_ARMY */
#include "soldiers.h"     /* unittype, UNIT_TYPE_COUNT */

#define MAP_SIZE  8

/* Tile ownership is stored as a Country value; EMPTY marks a free tile.
 * There is no "player two": the opposing side is computer controlled. */
#define EMPTY          (-1)

/* Return codes for place_unit() */
#define PLACE_OK        0
#define PLACE_BOUNDS   -1
#define PLACE_OCCUPIED -2

typedef struct {
    int      owner;   /* EMPTY, or a Country value */
    unittype unit;
} MapCell;

/* The board itself: declared here, defined in old_version.c */
extern MapCell Board[MAP_SIZE][MAP_SIZE];

void init_map(void);
void print_map(void);
int  place_unit(int owner, unittype type, int row, int col);
int  deploy_units(CountryData *player);           /* loops until the player enters -1 */
int  place_unit_interactive(CountryData *player); /* 1 = continue, 0 = finish */

/* Implemented in recruit.c and barracks.c */
const char *get_unit_name_switch(unittype u);
int         check_barracks(unittype u);

#endif
