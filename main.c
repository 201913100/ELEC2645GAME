#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "barracks.h"
#include "battle.h"
#include "country.h"
#include "menu.h"

/* A game lasts at most 30 turns, and each turn advances the year by 5.
 * Reaching the limit with no winner is a draw. */
#define TURN_MAX        30
#define YEARS_PER_TURN  5

/* Every distinct screen or phase of the game is a state. The main loop
 * holds the current AppState and dispatches on it, so the transitions
 * are explicit rather than implied by the menu selection. */
typedef enum {
    CAMP_SELECT,   /* choose a country */
    MAIN_MENU,     /* command menu */
    RECRUIT,       /* recruitment screen */
    VIEW_STATUS,   /* barracks / army status */
    TREASURY,      /* income report */
    TERRITORY,     /* cities held and next objective */
    TURN_END,      /* battle, income, year advance */
    VICTORY,
    DEFEAT,
    DRAW,
    EXIT
} AppState;

/* command_menu() returns 0-5; translate that into the next state. */
static AppState state_from_command(int command)
{
    switch (command)
    {
    case 0:  return EXIT;
    case 1:  return RECRUIT;
    case 2:  return VIEW_STATUS;
    case 3:  return TREASURY;
    case 4:  return TERRITORY;
    case 5:  return TURN_END;
    default: return MAIN_MENU;   /* invalid choice: redraw the menu */
    }
}

int main(void)
{
    AppState state = CAMP_SELECT;

    Country player = CAS;
    CountryData *me = &CountryList[CAS];

    int year = 1085;
    int turn = 1;

    srand((unsigned)time(NULL));

    while (state != EXIT)
    {
        switch (state)
        {
        case CAMP_SELECT:
        {
            int choice = startmanu();

            if (choice <= 0)
            {
                state = EXIT;
                break;
            }

            player = (Country)(choice - 1);
            me = &CountryList[player];

            init_barracks();
            battle_init(player);   /* random enemy from the other faction */

            printf("Your selected country is: %s\n", get_country_name(player));
            printf("Your enemy is: %s\n", get_country_name(battle_enemy()));

            state = MAIN_MENU;
            break;
        }

        case MAIN_MENU:
            state = state_from_command(command_menu(player, year));
            break;

        case RECRUIT:
            recrument(me);
            state = MAIN_MENU;
            break;

        case VIEW_STATUS:
            armystate();
            state = MAIN_MENU;
            break;

        case TREASURY:
            check_income(player, CountryList);
            state = MAIN_MENU;
            break;

        case TERRITORY:
            territory(player, CountryList);
            state = MAIN_MENU;
            break;

        case TURN_END:
        {
            Country enemy = battle_enemy();

            /* One turn = one battle, then income and the year advance. */
            do_battle(player);

            if (CountryList[enemy].citynum <= 0)
            {
                state = VICTORY;
                break;
            }

            if (me->citynum <= 0)
            {
                state = DEFEAT;
                break;
            }

            me->gold += calculate_income(me);
            turn++;
            year += YEARS_PER_TURN;

            if (turn > TURN_MAX)
            {
                state = DRAW;
                break;
            }

            printf("\nTurn %d/%d - year %d AD. Treasury: %d gold.\n",
                   turn, TURN_MAX, year, me->gold);

            state = MAIN_MENU;
            break;
        }

        case VICTORY:
            printf("\n*** VICTORY - %s has lost every city ***\n",
                   get_country_name(battle_enemy()));
            state = EXIT;
            break;

        case DEFEAT:
            printf("\n*** DEFEAT - you have lost every city ***\n");
            state = EXIT;
            break;

        case DRAW:
            printf("\n*** DRAW - the %d-turn limit has been reached ***\n",
                   TURN_MAX);
            state = EXIT;
            break;

        case EXIT:
            break;
        }
    }

    printf("The campaign has ended. Farewell, Commander.\n");
    return 0;
}
