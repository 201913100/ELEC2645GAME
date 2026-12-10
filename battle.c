#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle.h"
#include "barracks.h"
#include "city.h"
#include "input.h"

/* 一场会战最多打多少轮，防止双方都打不动时死循环 */
#define MAX_ROUNDS 12

/* ==================== 军队 ==================== */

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

/* 电脑组军：在预算内随机挑它能招的兵种，直到钱花完。
 * 注意：这里不设人数上限 —— 电脑的兵种最高只有 100 金，
 * 若同时卡在 30 人，它最多只能凑出 3000 金，反而比玩家弱得多。 */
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
            break;   /* 剩下的钱连最便宜的兵都买不起 */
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

/* ==================== 结算 ==================== */

/* 一轮的交锋：按攻防比例分配伤害，再随机浮动 ±10%。
 * 不用"攻击减防御"，否则堆防御的一方几乎不掉血。 */
static int roll_damage(int attack, int defence) {
    int roll  = 90 + rand() % 21;      /* 0.90 ~ 1.10 */
    int power = attack * roll / 100;
    int dmg;

    if (power <= 0) {
        return 10;
    }

    dmg = power * 300 / (power + defence);

    if (dmg < 10) {
        dmg = 10;                      /* 至少 10 点，保证战斗会推进 */
    }

    return dmg;
}

/* 按造价从便宜到贵扣兵：贵的兵活得更久，这就是"price-weighted losses" */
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

        /* 记录每一种兵死了多少 */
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

    /* 打满轮数还没分出胜负：比双方剩余军队的造价 */
    if (army_value(mine) > army_value(theirs)) return 1;
    if (army_value(mine) < army_value(theirs)) return -1;

    return 0;
}

/* ==================== 对外流程 ==================== */

/* 本局的对手：开局随机挑一个敌对阵营的国家 */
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

/* 基督徒只能打穆斯林，反之亦然 */
int can_attack(Country a, Country b) {
    return get_faction(a) != get_faction(b);
}

/* 把败方最后一座城划给胜方（首都留在最后） */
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

/* 打印一方的战损：先给总数，再按兵种细分 */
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

    /* 电脑的预算跟着你的军队价值浮动，0.7 ~ 1.0 倍。
     * 你的兵要花金币，电脑是凭空刷的，所以给它一个折扣才公平。 */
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

    /* 活下来的兵写回兵营，战死的就没了 */
    army_to_barracks(&mine);

    /* 军队规模跟着幸存者走，否则打光之后永远卡在 30/30 招不了兵 */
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

    /* 不要立刻弹回主菜单：让玩家看完战报再继续 */
    int wait = -1;

    while (wait != 0) {
        if (!read_integer("\nPress [0] to continue: ", &wait) && feof(stdin)) {
            break;
        }
    }

    return result;
}
