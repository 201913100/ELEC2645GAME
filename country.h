#ifndef  COUNTRY_H
#define  COUNTRY_H
#define COUNTRY_ENUM 5 
typedef enum
{  
   //CAS
   Toledo=0,
   Burgos,
   Sevilla,
   Corduba,
   Valladolid,
   //ARG
   	Zaragoza,
    Barcelona,
    Valencia,
    Huesca,
    Tarragona,
   //POG
    Lisboa,
    Coimbra,
    Porto,
    Evora,
    Santarem,
   //GRA
    Granada,
    Malaga,
    Almeria,
    Guadix,
    Ronda,
    //MAR
    Fez,
    Marrakech,
    Meknes,
    Taza,
    Sala
} City;
typedef enum
{
    CAS = 0,//Castile
    ARG,//Aragon
    POG,//Portugal
    GRA,//Granada
    MAR//Marinid 
} Country;

/* Two factions. Countries inside the same faction may not fight each other. */
typedef enum
{
    CHRISTIAN = 0,
    MUSLIM
} Faction;

typedef struct
{
    Country country;
    int gold;        
    int manpower;     
    City city[10];//max vlaue of city should be 10
    int citynum;    
    int armySize;     
} CountryData;
/* Maximum number of units a country may own (barracks + deployed). */
#define MAX_ARMY 30

extern CountryData CountryList[COUNTRY_ENUM];

Faction get_faction(Country country);
const char *get_country_name(Country country);

#endif