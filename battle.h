#ifndef BATTLE_H
#define BATTLE_H

#include "country.h"      /* CountryData, MAX_ARMY, COUNTRY_ENUM */
#include "soldiers.h"     /* unittype, UNIT_TYPE_COUNT */

/* 一支军队：只按兵种记数量，不在地图上摆位置 */
typedef struct {
    int count[UNIT_TYPE_COUNT];
} Army;

/* 一场会战的战果统计 */
typedef struct {
    int rounds;           /* 一共打了几轮 */
    int your_loss_units;  /* 你损失的单位数 */
    int enemy_loss_units; /* 敌方损失的单位数 */
    int your_loss_gold;   /* 你损失的造价 */
    int enemy_loss_gold;  /* 敌方损失的造价 */
    int your_units_left;  /* 你剩下的单位数 */
    int enemy_units_left; /* 敌方剩下的单位数 */
    int your_loss_by_type[UNIT_TYPE_COUNT];  /* 按兵种细分的损失 */
    int enemy_loss_by_type[UNIT_TYPE_COUNT];
} BattleReport;

/* 兵营库存 <-> 军队 */
void army_from_barracks(Army *a);
void army_to_barracks(const Army *a);

/* 电脑按预算随机组军 */
void army_random(Army *a, Country country, int budget_gold);

/* 统计。attack / defence 用输出指针，符合规格要求 */
void army_attack(const Army *a, int *out);
void army_defence(const Army *a, int *out);
int  army_health(const Army *a);
int  army_value(const Army *a);
int  army_units(const Army *a);

/* 会战：返回 1=胜, 0=平, -1=负 */
int  fight(Army *mine, Army *theirs, BattleReport *report);

/* 开局随机指定一个敌对阵营的国家作为本局对手 */
void    battle_init(Country player);
Country battle_enemy(void);

/* 同阵营不可开战：基督徒只能打穆斯林，反之亦然 */
int  can_attack(Country a, Country b);

/* 一整套流程：组军 -> 打 -> 残兵写回兵营 -> 占领城市 -> 打印战报。返回 1/0/-1 */
int  do_battle(Country player);

/* recruit.c 中实现 */
const char *get_unit_name_switch(unittype u);

#endif
