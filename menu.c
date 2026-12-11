#include<stdio.h>
#include<ctype.h>
#include"menu.h"
#include"recruit.h"
#include"barracks.h"
#include"battle.h"
#include"city.h"
#include "country.h"
#include "input.h"

/* Ruler of each country, used by the faction banner of the command menu. */
static const char *const CountryRuler[COUNTRY_ENUM] = {
    "ALFONSO VI", "ALFONSO II", "AFONSO I", "MUHAMMAD I", "ABU YUSUF YA'QUB"
};

/* CityName is mixed case; the menu shows it in capitals. */
static const char *upper_name(const char *name)
{
    static char buffer[64];
    size_t i = 0;

    while (name[i] != '\0' && i < sizeof(buffer) - 1)
    {
        buffer[i] = (char)toupper((unsigned char)name[i]);
        i++;
    }
    buffer[i] = '\0';

    return buffer;
}

/* Read an integer, re-prompting on invalid input; 0 if stdin closes. */
static int ask_number(const char *prompt, int *value)
{
    while (!read_integer(prompt, value))
    {
        if (feof(stdin))
        {
            return 0;
        }
        printf("Invalid input - please enter a number.\n");
    }

    return 1;
}

/* Clear the screen with ANSI escapes: lighter than system("clear"), and shell-free. */
static void clear_screen(void)
{
    printf("\033[2J\033[H");
}

int startmanu(void){
    int playercountry=0;

        printf(
    "+================================================================+\n"
    "|                                                                |\n"
    "|                  R E C O N Q U I S T A                         |\n"
    "|                     THE IBERIAN CAMPAIGNS                      |\n"
    "|                                                                |\n"
    "|             For Faith, Crown and the Iberian Lands             |\n"
    "|                                                                |\n"
    "+================================================================+\n"
    "|                                                                |\n"
    "|                     SELECT YOUR FACTION                        |\n"
    "|                                                                |\n"
    "|       CHRISTIAN KINGDOMS             ISLAMIC SULTANATES         |\n"
    "|                                                                |\n"
    "|              |>>>|                         _|_                 |\n"
    "|              |   |                        /   \\                |\n"
    "|          _  _|   |_  _                  /_______\\               |\n"
    "|         | |_|     |_| |                |         |              |\n"
    "|         |             |             ___|    |    |___           |\n"
    "|     ____|_____________|____         |              |             |\n"
    "|    |                       |        |______________|             |\n"
    "|    |        CASTLE         |        |    MOSQUE    |             |\n"
    "|    |_______________________|        |______________|             |\n"
    "|                                                                |\n"
    "|      CASTILE / ARAGON  /PORTUGAL              GRANADA / MARINID|\n"
    "|                                                                |\n"
    "+================================================================+\n"
    "|                                                                |\n"
    "|   [1] CASTILE       Kingdom of Castile                          |\n"
    "|       The Crown of the Northern Kingdoms                        |\n"
    "|                                                                |\n"
    "|   [2] ARAGON        Crown of Aragon                             |\n"
    "|       Lords of the Mediterranean                                |\n"
    "|                                                                |\n"
    "|   [3] PORTUGAL      Kingdom of Portugal                         |\n"
    "|       Guardians of the Atlantic                                 |\n"
    "|                                                                |\n"
    "|   [4] GRANADA       Emirate of Granada                          |\n"
    "|       The Last Stronghold of Al-Andalus                         |\n"
    "|                                                                |\n"
    "|   [5] MARINID       Marinid Sultanate                           |\n"
    "|       The Power of the Maghreb                                  |\n"
    "|                                                                |\n"
    "+================================================================+\n"
    "|                                                                |\n"
    "|                       [0] EXIT                                 |\n"
    "|                                                                |\n"
    "|             Choose your destiny, Commander...                  |\n"
    "|                                                                |\n"
    "+================================================================+\n"
);



    if (!ask_number("Enter your choice: ", &playercountry))
    {
        return 0;
    }
switch(playercountry){
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    return playercountry;
    case 0: return 0;
    default: printf("you can just type here from 0 to 5.\n");return -1;
}
}
int crsmenu(Country country, int year)
{
    clear_screen();
    int playerbehavior=0;
    printf(
        "+================================================================+\n"
        "|                                                                |\n"
        "|                              .-.                               |\n"
        "|                               |                                |\n"
        "|                           ----+----                            |\n"
        "|                               |                                |\n"
        "|                               |                                |\n"
        "|                               |                                |\n"
        "|                                                                |\n"
        "|                    THE IBERIAN CAMPAIGNS                       |\n"
        "|                         YEAR: %d AD                          |\n"
        "|                                                                |\n"
        "+================================================================+\n"
        "|                                                                |\n"
        "|   FACTION: %-52s|\n"
        "|   RULER:   %-52s|\n"
        "|   CAPITAL: %-52s|\n"
        "|                                                                |\n"
        "+================================================================+\n"
        "|                                                                |\n"
        "|                       ROYAL COMMAND                            |\n"
        "|                                                                |\n"
        "|   [1] RECRUITMENT                                              |\n"
        "|       Recruit soldiers and strengthen your army               |\n"
        "|                                                                |\n"
        "|   [2] MILITARY STATUS                                          |\n"
        "|       Inspect troops, unit types and military strength         |\n"
        "|                                                                |\n"
        "|   [3] TREASURY & ECONOMY                                       |\n"
        "|       Check gold, income and expenses                          |\n"
        "|                                                                |\n"
        "|   [4] TERRITORY & CITIES                                       |\n"
        "|       Inspect controlled cities and territorial expansion     |\n"
        "|                                                                |\n"
        "|   [5] NEXT TURN                                                |\n"
        "|       End the current turn and advance the campaign            |\n"
        "|                                                                |\n"
        "|   [0] EXIT GAME                                                |\n"
        "|                                                                |\n"
        "+================================================================+\n"
        "|                                                                |\n"
        "|          The fate of Iberia rests in your hands.               |\n"
        "|                                                                |\n"
        "|                     ENTER YOUR COMMAND:                        |\n"
        "+================================================================+\n"
    , year, get_country_name(country), CountryRuler[country],
      upper_name(CityName[CountryList[country].city[0]]));
    if (!ask_number("Enter your choice: ", &playerbehavior))
    {
        return 0;
    }
    switch(playerbehavior){
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    return playerbehavior;
    case 0: return 0;
    default: printf("you can just type here from 0 to 5.\n");return -1;
}
}

int muhmenu(Country country, int year)
{
    clear_screen();
    int playerbehavior=0;
    printf(
        "+================================================================+\n"
        "|                                                                |\n"
        "|                         ______________                         |\n"
        "|                        |              |                        |\n"
        "|                        |    ______    |                        |\n"
        "|                        |   /      \\   |                        |\n"
        "|                        |  /        \\  |                        |\n"
        "|                        | |          | |                        |\n"
        "|                        |_|__________|_|                        |\n"
        "|                                                                |\n"
        "|                    THE IBERIAN CAMPAIGNS                       |\n"
        "|                         YEAR: %d AD                            |\n"
        "|                                                                |\n"
        "+================================================================+\n"
        "|                                                                |\n"
        "|   FACTION: %-52s|\n"
        "|   RULER:   %-52s|\n"
        "|   CAPITAL: %-52s|\n"
        "|                                                                |\n"
        "+================================================================+\n"
        "|                                                                |\n"
        "|                       ROYAL COMMAND                            |\n"
        "|                                                                |\n"
        "|   [1] RECRUITMENT                                              |\n"
        "|       Recruit soldiers and strengthen your army               |\n"
        "|                                                                |\n"
        "|   [2] MILITARY STATUS                                          |\n"
        "|       Inspect troops, unit types and military strength        |\n"
        "|                                                                |\n"
        "|   [3] TREASURY & ECONOMY                                       |\n"
        "|       Check gold, income and expenses                          |\n"
        "|                                                                |\n"
        "|   [4] TERRITORY & CITIES                                       |\n"
        "|       Inspect controlled cities and territorial expansion     |\n"
        "|                                                                |\n"
        "|   [5] NEXT TURN                                                |\n"
        "|       End the current turn and advance the campaign            |\n"
        "|                                                                |\n"
        "|   [0] EXIT GAME                                                |\n"
        "|                                                                |\n"
        "+================================================================+\n"
        "|                                                                |\n"
        "|          The fate of Iberia rests in your hands.               |\n"
        "|                                                                |\n"
        "|                     ENTER YOUR COMMAND:                        |\n"
        "+================================================================+\n"
    , year, get_country_name(country), CountryRuler[country],
      upper_name(CityName[CountryList[country].city[0]]));
    if (!ask_number("Enter your choice: ", &playerbehavior))
    {
        return 0;
    }
    switch(playerbehavior){
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    return playerbehavior;
    case 0: return 0;
    default: printf("you can just type here from 0 to 5.\n");return -1;
}
}


int armystate(void){
    clear_screen();
    print_barracks();
     printf("press 0 to last page");
     int playerbehavior=0;
     if (!read_integer("", &playerbehavior)) {
         return -1;
     }
      switch(playerbehavior){
    case 0: return 0;
    default: printf("you can just type here from 0 .\n");return -1;
}

}

int recrument(CountryData *player){
    clear_screen();
    int army=0;
    start_recruiting(player);
    printf("press[0] to close this page");
    if (!read_integer("", &army)) {
        return -1;
    }
    switch(army){
    case 0: return 0;
    default: printf("you can just type 0 here.\n");return -1;
}
}

int territory(Country player, const CountryData *country_list)
{
    clear_screen();

    // Check country ID
    if (player < CAS || player > MAR)
    {
        return -1;
    }

    // Get country data
    const CountryData *countrydata =
        &country_list[player];

    // Check whether the country has any cities
    if (countrydata->citynum <= 0)
    {
        printf("No controlled cities!\n");
        return -1;
    }

    // Get capital (the first city in the array)
    City capital = countrydata->city[0];

    // Next objective: the enemy's outermost city
    Country enemy = battle_enemy();
    const CountryData *foe = &country_list[enemy];
    int next_objective = -1;

    if (foe->citynum > 0)
    {
        next_objective = foe->city[foe->citynum - 1];
    }

    // Display territory
    printf(
        "+======================================+\n"
        "|              TERRITORY               |\n"
        "+======================================+\n"
    );

    // Display capital
    printf("|  CAPITAL: %-25s|\n", CityName[capital]);
    printf("|  ENEMY:   %-25s|\n", get_country_name(enemy));

    printf("|                                      |\n");
    printf("|  CONTROLLED CITIES:                  |\n");

    // Display all controlled cities
    for (int i = 0; i < countrydata->citynum; i++)
    {
        City city = countrydata->city[i];

        printf("|  [%d] %-32s|\n",
               i + 1,
               CityName[city]);
    }

    printf("|                                      |\n");
    printf("|  NEXT OBJECTIVE:                     |\n");

    // Display next objective
    if (next_objective != -1)
    {
        printf("|  %-37s|\n", CityName[next_objective]);
    }
    else
    {
        printf("|  %-37s|\n", "No further objectives");
    }

    printf("|                                      |\n");
    printf("|  [0] Return                          |\n");
    printf("+======================================+\n");
    printf("Cities held - %s: %d, %s: %d\n",
           get_country_name(player), countrydata->citynum,
           get_country_name(enemy), foe->citynum);

    // Wait for player input
    int state;

    if (!ask_number("Enter your choice: ", &state))
    {
        return -1;
    }

    if (state == 0)
    {
        return 0;
    }

    printf("Invalid choice. Please enter 0.\n");

    return -1;
}
 
/* Tax income per turn, based on the number of cities held. */
int calculate_income(const CountryData *country){
    if (country->citynum == 1) return 1000;
    if (country->citynum == 2) return 1800;
    if (country->citynum > 2)  return 1800 + (country->citynum - 2) * 500;
    return 0;
}

void check_income(Country player, const CountryData *country_list){
    clear_screen();
    CountryData my = country_list[player]; 
    int income = calculate_income(&my);
    printf(
    "\n"
    "+======================================+\n"
    "|            ROYAL TREASURY            |\n"
    "+======================================+\n"
    "|                                      |\n"
    "|  YOUR LORDSHIP,                      |\n"
    "|  The royal treasury report:          |\n"
    "|                                      |\n"
    "|  CURRENT GOLD:       %d       |\n"
    "|  TAX INCOME:         %d       |\n"
    "|                                      |\n"
    "+======================================+\n"
    "|  May your kingdom prosper!           |\n"
    "+======================================+\n",
    my.gold, income
);

    /* Pause like the other screens, or the menu's clear-screen wipes it instantly. */
    int wait = -1;

    while (wait != 0)
    {
        if (!ask_number("Press [0] to continue: ", &wait))
        {
            return;
        }
    }
}

/* Pick the menu variant by faction: cross for Christian, mosque for Muslim. */
int command_menu(Country country, int year)
{
    if (get_faction(country) == CHRISTIAN)
    {
        return crsmenu(country, year);
    }

    return muhmenu(country, year);
}




