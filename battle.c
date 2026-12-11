#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle.h"
#include "barracks.h"
#include "city.h"
#include "input.h"

/* Hard limit on rounds, so a stalemate cannot loop forever. */
#define MAX_ROUNDS 12

/* ==================== Armies ==================== */

void army_from_barracks(Army *a) {
    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        a->count[i] = inventory[i];
    }
}

void army_to_barracks(const Army *a) {
    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        inventory[i] = a->count[i];
    }
}

/* Build an AI army: pick randomly among the units the country can
 * recruit, until the budget runs out.
 *
 * Note: there is deliberately no unit cap here. The AI's most
 * expensive unit costs 100 gold, so capping it at 30 units would
 * limit it to about 3000 gold and make it far weaker than the player. */
void army_random(Army *a, Country country, int budget_gold) {
    memset(a, 0, sizeof(*a));

    while (budget_gold > 0) {
        int options[UNIT_TYPE_COUNT];
        int n = 0;

        for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
            if (is_soldier_allowed(country, (unittype)i) &&
                SoldierList[i].cost <= budget_gold) {
                options[n++] = i;
            }
        }

        if (n == 0) {
            break;   /* nothing left that the remaining gold can buy */
        }

        int pick = options[rand() % n];
        a->count[pick]++;
        budget_gold -= SoldierList[pick].cost;
    }
}

int army_units(const Army *a) {
    int total = 0;

    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        total += a->count[i];
    }

    return total;
}

int army_value(const Army *a) {
    int total = 0;

    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        total += a->count[i] * SoldierList[i].cost;
    }

    return total;
}

int army_health(const Army *a) {
    int total = 0;

    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        total += a->count[i] * SoldierList[i].health;
    }

    return total;
}

void army_attack(const Army *a, int *out) {
    int total = 0;

    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        total += a->count[i] * SoldierList[i].attack;
    }

    *out = total;
}

void army_defence(const Army *a, int *out) {
    int total = 0;

    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        total += a->count[i] * SoldierList[i].defense;
    }

    *out = total;
}

/* ==================== Resolution ==================== */

/* One round of combat: damage is allocated by the ratio of attack to
 * defence, with a random +/-10% factor. A plain attack-minus-defence
 * formula would let a defensive stack shrug off almost everything. */
static int roll_damage(int attack, int defence) {
    int roll  = 90 + rand() % 21;      /* 0.90 ~ 1.10 */
    int power = attack * roll / 100;
    int dmg;

    if (power <= 0) {
        return 10;
    }

    dmg = power * 300 / (power + defence);

    if (dmg < 10) {
        dmg = 10;                      /* at least 10, so a battle always progresses */
    }

    return dmg;
}

/* Remove cheap units first, so expensive ones survive longer: price-weighted losses. */
static void apply_damage(Army *a, int damage) {
    while (damage > 0 && army_units(a) > 0) {
        int pick = -1;

        for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
            if (a->count[i] <= 0) continue;
            if (pick < 0 || SoldierList[i].cost < SoldierList[pick].cost) {
                pick = i;
            }
        }

        if (pick < 0) break;

        a->count[pick]--;
        damage -= SoldierList[pick].health;
    }
}

int fight(Army *mine, Army *theirs, BattleReport *report) {
    memset(report, 0, sizeof(*report));

    while (army_units(mine) > 0 && army_units(theirs) > 0 &&
           report->rounds < MAX_ROUNDS) {
        int my_atk = 0, my_def = 0;
        int en_atk = 0, en_def = 0;

        army_attack(mine, &my_atk);
        army_defence(mine, &my_def);
        army_attack(theirs, &en_atk);
        army_defence(theirs, &en_def);

        int dmg_to_enemy = roll_damage(my_atk, en_def);
        int dmg_to_me    = roll_damage(en_atk, my_def);

        int my_units_before = army_units(mine);
        int en_units_before = army_units(theirs);
        int my_gold_before  = army_value(mine);
        int en_gold_before  = army_value(theirs);
        int my_count_before[UNIT_TYPE_COUNT];
        int en_count_before[UNIT_TYPE_COUNT];

        for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
            my_count_before[i] = mine->count[i];
            en_count_before[i] = theirs->count[i];
        }

        apply_damage(theirs, dmg_to_enemy);
        apply_damage(mine, dmg_to_me);

        report->your_loss_units  += my_units_before - army_units(mine);
        report->enemy_loss_units += en_units_before - army_units(theirs);
        report->your_loss_gold   += my_gold_before - army_value(mine);
        report->enemy_loss_gold  += en_gold_before - army_value(theirs);

        /* Record how many of each type died. */
        for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
            report->your_loss_by_type[i]  += my_count_before[i] - mine->count[i];
            report->enemy_loss_by_type[i] += en_count_before[i] - theirs->count[i];
        }

        report->rounds++;
    }

    report->your_units_left  = army_units(mine);
    report->enemy_units_left = army_units(theirs);

    if (report->enemy_units_left == 0) return 1;
    if (report->your_units_left == 0)  return -1;

    /* Round limit reached with both sides alive: compare remaining gold value. */
    if (army_value(mine) > army_value(theirs)) return 1;
    if (army_value(mine) < army_value(theirs)) return -1;

    return 0;
}

/* ==================== Public flow ==================== */

/* This game's opponent, chosen at random from the opposing faction. */
static Country EnemyCountry = GRA;

void battle_init(Country player) {
    Faction mine = get_faction(player);
    Country candidates[COUNTRY_ENUM];
    int n = 0;

    for (int c = 0; c < COUNTRY_ENUM; c++) {
        if (get_faction((Country)c) != mine) {
            candidates[n++] = (Country)c;
        }
    }

    EnemyCountry = candidates[rand() % n];
}

Country battle_enemy(void) {
    return EnemyCountry;
}

/* Christians can only fight Muslims, and vice versa. */
int can_attack(Country a, Country b) {
    return get_faction(a) != get_faction(b);
}

/* Transfer the loser's outermost city to the winner; the capital falls last. */
static void transfer_city(Country winner, Country loser) {
    CountryData *w = &CountryList[winner];
    CountryData *l = &CountryList[loser];
    City taken;

    if (l->citynum <= 0) {
        return;
    }

    taken = l->city[--l->citynum];

    if (w->citynum < 10) {
        w->city[w->citynum++] = taken;
    }

    CityList[(int)taken].country = winner;
}

static void print_army(const char *label, const Army *a) {
    int atk = 0, def = 0;

    army_attack(a, &atk);
    army_defence(a, &def);

    printf("%s: %d units, %d gold, atk %d, def %d\n",
           label, army_units(a), army_value(a), atk, def);

    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        if (a->count[i] > 0) {
            printf("    %-12s x%d\n", get_unit_name_switch((unittype)i), a->count[i]);
        }
    }
}

/* Print one side's losses: the total first, then a per-type breakdown. */
static void print_losses(const char *label, const int *by_type,
                         int units, int gold) {
    int any = 0;

    printf("%s: %d units (%d gold)\n", label, units, gold);

    for (int i = 0; i < UNIT_TYPE_COUNT; i++) {
        if (by_type[i] > 0) {
            printf("    %-12s x%d\n",
                   get_unit_name_switch((unittype)i), by_type[i]);
            any++;
        }
    }

    if (!any) {
        printf("    (none)\n");
    }
}

int do_battle(Country player) {
    Country enemy_country = battle_enemy();

    Army mine;
    Army theirs;
    BattleReport report;

    if (!can_attack(player, enemy_country)) {
        printf("\n%s and %s are of the same faction and cannot fight.\n",
               get_country_name(player), get_country_name(enemy_country));
        return 0;
    }

    army_from_barracks(&mine);

    if (army_units(&mine) == 0) {
        printf("\nYou have no troops. Recruit some soldiers first.\n");
        return 0;
    }

    /* The AI budget tracks your army value at 0.7-1.0x. Your troops cost
     * gold while the AI's are free, so a discount keeps it fair. */
    int budget = army_value(&mine) * (70 + rand() % 31) / 100;
    if (budget < 150) {
        budget = 150;
    }
    army_random(&theirs, enemy_country, budget);

    printf("\n=== BATTLE: %s vs %s ===\n",
           get_country_name(player), get_country_name(enemy_country));
    print_army("Your army ", &mine);
    print_army("Enemy army", &theirs);

    int result = fight(&mine, &theirs, &report);

    printf("\n--- %d round(s) ---\n", report.rounds);
    print_losses("Your losses ", report.your_loss_by_type,
                 report.your_loss_units, report.your_loss_gold);
    print_losses("Enemy losses", report.enemy_loss_by_type,
                 report.enemy_loss_units, report.enemy_loss_gold);
    printf("Your survivors: %d units\n", report.your_units_left);

    /* Survivors go back to the barracks; the dead are gone. */
    army_to_barracks(&mine);

    /* Army size follows the survivors, or a wiped army stays stuck at 30/30. */
    CountryList[player].armySize = army_units(&mine);

    if (result > 0) {
        if (CountryList[enemy_country].citynum > 0) {
            City taken = CountryList[enemy_country].city[
                             CountryList[enemy_country].citynum - 1];
            transfer_city(player, enemy_country);
            printf("\nRESULT: VICTORY - %s has fallen to %s!\n",
                   CityName[taken], get_country_name(player));
        } else {
            printf("\nRESULT: VICTORY - the enemy has no cities left.\n");
        }
    } else if (result < 0) {
        if (CountryList[player].citynum > 0) {
            City lost = CountryList[player].city[CountryList[player].citynum - 1];
            transfer_city(enemy_country, player);
            printf("\nRESULT: DEFEAT - %s has fallen to %s!\n",
                   CityName[lost], get_country_name(enemy_country));
        } else {
            printf("\nRESULT: DEFEAT - you have no cities left.\n");
        }
    } else {
        printf("\nRESULT: DRAW - no city changes hands.\n");
    }

    printf("Cities held - %s: %d, %s: %d\n",
           get_country_name(player), CountryList[player].citynum,
           get_country_name(enemy_country), CountryList[enemy_country].citynum);

    /* Do not jump straight back to the menu: let the player read the report. */
    int wait = -1;

    while (wait != 0) {
        if (!read_integer("\nPress [0] to continue: ", &wait) && feof(stdin)) {
            break;
        }
    }

    return result;
}
