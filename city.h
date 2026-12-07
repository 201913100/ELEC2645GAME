#ifndef  CITY_H
#define  CITY_H
#include "country.h"
typedef struct
{   
    City city;
    Country country;
    int gold;        
    int manpower;          
} CityData;
// prepare for CityData CityList
#define CITY_NUM 25

#define C_TOL  0
#define C_BUR  1
#define C_SEV  2
#define C_COR  3
#define C_VAL  4

#define C_ZAR  5
#define C_BAR  6
#define C_VLC  7
#define C_HUE  8
#define C_TAR  9

#define C_LIS  10
#define C_COI  11
#define C_POR  12
#define C_EVO  13
#define C_SAN  14

#define C_GRA  15
#define C_MAL  16
#define C_ALM  17
#define C_GUA  18
#define C_RON  19

#define C_FEZ  20
#define C_MAR  21
#define C_MEK  22
#define C_TAZ  23
#define C_SAL  24

extern CityData CityList[CITY_NUM];
extern const char *CityName[];
#endif