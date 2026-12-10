// ELEC2645 Unit 2 Project - unit tests
//
// This file is compiled as a separate executable. It links the
// non-interactive modules (battle.c, barracks.c, ...) but not main.c or
// menu.c, so no test requires keyboard input.

#include <stdio.h>

#include "battle.h"
#include "barracks.h"
#include "country.h"
#include "soldiers.h"

static int tests_run = 0;
static int tests_failed = 0;

static void check_int(const char *test_name, int expected, int actual)
{
    tests_run++;

    printf("Test: %s\n", test_name);
    printf("  Expected: %d\n", expected);
    printf("  Actual:   %d\n", actual);

    if (expected == actual)
    {
        printf("  Result:   PASS\n\n");
    }
    else
    {
        printf("  Result:   FAIL\n\n");
        tests_failed++;
    }
}

static void check_bool(const char *test_name, int condition)
{
    tests_run++;

    printf("Test: %s\n", test_name);
    printf("  Condition: %s\n", condition ? "true" : "false");

    if (condition)
    {
        printf("  Result:   PASS\n\n");
    }
    else
    {
        printf("  Result:   FAIL\n\n");
        tests_failed++;
    }
}

int main(void)
{
    Army army;
    Army mine;
    Army theirs;
    BattleReport report;
    int attack = -1;
    int defence = -1;

    // An army built from the barracks: 3 Spearmen cost 50 each and have
    // attack 30 / defence 60, so the totals are 150, 90 and 180.
    init_barracks();
    add_to_barracks(Spearmen, 3);
    army_from_barracks(&army);

    check_int("three spearmen give three units", 3, army_units(&army));
    check_int("three spearmen are worth 150 gold", 150, army_value(&army));

    // attack and defence are returned through output pointers.
    army_attack(&army, &attack);
    army_defence(&army, &defence);

    check_int("three spearmen attack for 90", 90, attack);
    check_int("three spearmen defend for 180", 180, defence);

    // A zero budget must produce an empty army.
    army_random(&army, CAS, 0);
    check_int("zero budget gives an empty army", 0, army_units(&army));

    // The random army must never cost more than the budget it was given.
    army_random(&army, CAS, 250);
    check_bool("random army stays within a 250 gold budget",
               army_value(&army) <= 250);

    // Same-faction countries cannot fight each other.
    check_int("Castile and Marinid are enemies", 1, can_attack(CAS, MAR));
    check_int("Castile and Aragon are allies", 0, can_attack(CAS, ARG));

    // A side with no units loses immediately.
    army_random(&mine, CAS, 0);
    army_random(&theirs, CAS, 100);

    check_int("an empty army loses the battle", -1,
              fight(&mine, &theirs, &report));

    printf("Tests run: %d\n", tests_run);
    printf("Tests failed: %d\n", tests_failed);

    if (tests_failed == 0)
    {
        printf("All tests passed.\n");
        return 0;
    }

    printf("Some tests failed.\n");
    return 1;
}
