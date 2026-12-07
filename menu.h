#ifndef menu_h
#define menu_h

#include "country.h"

int startmanu(void);
int crsmenu(Country country, int year);
int muhmenu(Country country, int year);
int command_menu(Country country, int year);
int armystate(void);
int recrument(CountryData *player);
int territory(Country player, const CountryData *country_list);
int calculate_income(const CountryData *country);
void check_income(Country player, const CountryData *country_list);

#endif
