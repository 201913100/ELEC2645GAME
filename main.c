#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "barracks.h"
#include "battle.h"
#include "country.h"
#include "menu.h"

/* 一局最多 30 回合，每回合推进 5 年；到 30 回合仍未分胜负即为 DRAW */
#define TURN_MAX        30
#define YEARS_PER_TURN  5

int main(void)
{
    int choice;
    int year = 1085;
    int turn = 1;
    int running = 1;

    srand((unsigned)time(NULL));

    choice = startmanu();

    if (choice <= 0)
    {
        printf("Game exited.\n");
        return 0;
    }

    Country player = (Country)(choice - 1);
    CountryData *me = &CountryList[player];

    init_barracks();
    battle_init(player);   /* 随机指定本局的敌对阵营国家 */

    printf("Your selected country is: %s\n", get_country_name(player));
    printf("Your enemy is: %s\n", get_country_name(battle_enemy()));

    while (running)
    {
        int command = command_menu(player, year);

        switch (command)
        {
        case 1:
            recrument(me);
            break;
        case 2:
            armystate();
            break;
        case 3:
            check_income(player, CountryList);
            break;
        case 4:
            territory(player, CountryList);
            break;
        case 5:
        {
            Country enemy = battle_enemy();

            /* 一回合 = 打一仗 -> 判胜负 -> 金币结算 -> 推进年份 */
            do_battle(player);

            if (CountryList[enemy].citynum <= 0)
            {
                printf("\n*** VICTORY - %s has lost every city ***\n",
                       get_country_name(enemy));
                running = 0;
                break;
            }

            if (me->citynum <= 0)
            {
                printf("\n*** DEFEAT - you have lost every city ***\n");
                running = 0;
                break;
            }

            me->gold += calculate_income(me);
            turn++;
            year += YEARS_PER_TURN;

            if (turn > TURN_MAX)
            {
                printf("\n*** DRAW - the %d-turn limit has been reached ***\n",
                       TURN_MAX);
                running = 0;
                break;
            }

            printf("\nTurn %d/%d - year %d AD. Treasury: %d gold.\n",
                   turn, TURN_MAX, year, me->gold);
            break;
        }
        case 0:
            running = 0;
            break;
        default:
            printf("Invalid command.\n");
            break;
        }
    }

    printf("The campaign has ended. Farewell, Commander.\n");
    return 0;
}
