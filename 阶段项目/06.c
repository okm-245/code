#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 防止头文件重复包含
#ifndef GAME_H
#define GAME_H

#define MAX_HEALTH 100

// 玩家结构体
// 在 Player 结构体中添加基础攻击力属性
typedef struct {
    char name[50];
    int health;
    int last_special1_turn;  
    int last_special2_turn;
    int base_attack_power;  // 基础攻击力
} Player;

// 在主函数中初始化玩家的基础攻击力
Player player1;
strcpy(player1.name, "玩家1");
player1.health = MAX_HEALTH;
player1.last_special1_turn = 0;
player1.last_special2_turn = 0;
player1.base_attack_power = 10;  // 玩家1的基础攻击力

Player player2;
strcpy(player2.name, "玩家2");
player2.health = MAX_HEALTH;
player2.last_special1_turn = 0;
player2.last_special2_turn = 0;
player2.base_attack_power = 8;  // 玩家2的基础攻击力



// 玩家行为枚举
typedef enum { ATTACK, DEFEND, SPECIAL1, SPECIAL2 } Action;

// 函数声明
void print_menu();
Action get_player_action(char *player_name);
void apply_action(Player *currentPlayer, Player *opponent, Action action, int turn);
void print_status(Player *player);
void player_turn(Player *currentPlayer, Player *opponent, int turn);


#endif

// 主函数
int main() {
    srand(time(NULL)); // 初始化随机数种子

    Player player1 = {"玩家1", MAX_HEALTH, 0, 0};
    Player player2 = {"玩家2", MAX_HEALTH, 0, 0};

    int turn = 0;

   // 主函数中的 while 循环修改为
while (player1.health > 0 && player2.health > 0) {
    printf("\n=== 回合 %d ===\n", ++turn);

    // 玩家1行动
    player_turn(&player1, &player2, turn);

    // 玩家2行动
    player_turn(&player2, &player1, turn);

    // 打印状态
    print_status(&player1);
    print_status(&player2);
}

   if (player1.health <= 0 && player2.health <= 0) {
    printf("游戏平局！\n");
} else if (player1.health <= 0) {
    printf("%s 胜利了！\n", player2.name);
} else if (player2.health <= 0) {
    printf("%s 胜利了！\n", player1.name);
}

    return 0;
}

void print_menu() {
    printf("1. \033[31m攻击\033[0m\n");
    printf("2. \033[34m防御/反击\033[0m\n");
    printf("3. \033[32m特殊技能(恢复)\033[0m\n");
    printf("4. \033[35m特殊技能(大招)\033[0m\n");
    printf("请选择你的行动(1-4):");
}

Action get_player_action(char *player_name) {
    char input[10];
    int choice;
    do {
        printf("%s,请输入你的行动(1-4):", player_name);
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &choice)!= 1) {
            choice = 0;  // 确保无效输入时进入循环
        }
    } while (choice < 1 || choice > 4);
    return choice - 1;
}

void apply_action(Player *currentPlayer, Player *opponent, Action action, int turn) {
    int attackDamage;
    switch (action) {
        case ATTACK:
            // 攻击伤害考虑基础攻击力和一定波动范围
            attackDamage = rand() % 5 + currentPlayer->base_attack_power;
            opponent->health -= attackDamage;
            break;
        case DEFEND:
            // 防御时减少受到的伤害，有 30%几率反击
            if (rand() % 100 < 50) {
                int counterDamage = rand() % 30 + 5;
                opponent->health -= counterDamage;
            }
            break;
        case SPECIAL1:
            // 特殊技能（恢复）每 4 回合才能使用一次
            if (turn - currentPlayer->last_special1_turn >= 4) {
                currentPlayer->health += 20;
                if (currentPlayer->health > MAX_HEALTH) {
                    currentPlayer->health = MAX_HEALTH;
                }
                currentPlayer->last_special1_turn = turn;
            } else {
                printf("特殊技能（恢复）还不能使用，还需 %d 回合。\n", 4 - (turn - currentPlayer->last_special1_turn));
            }
            break;
        case SPECIAL2:
            // 特殊技能（大招）每 4 回合才能使用一次
            if (turn - currentPlayer->last_special2_turn >= 4) {
                opponent->health -= 20;
                currentPlayer->last_special2_turn = turn;
            } else {
                printf("特殊技能（大招）还不能使用，还需 %d 回合。\n", 4 - (turn - currentPlayer->last_special2_turn));
            }
            break;
    }
}

void print_status(Player *player) {
    printf("%s 当前生命值：\033[31m%d\033[0m\n", player->name, player->health);
    // 显示特殊技能（恢复）冷却时间
    if (turn - player->last_special1_turn < 4) {
        printf("%s 的特殊技能（恢复）还需 %d 回合冷却完毕。\n", player->name, 4 - (turn - player->last_special1_turn));
    }
    // 显示特殊技能（大招）冷却时间
    if (turn - player->last_special2_turn < 4) {
        printf("%s 的特殊技能（大招）还需 %d 回合冷却完毕。\n", player->name, 4 - (turn - player->last_special2_turn));
    }
}
void player_turn(Player *currentPlayer, Player *opponent, int turn) {
    // 显示回合信息和当前玩家信息
    printf("%s 的回合：\n", currentPlayer->name);
    print_menu();
    Action action = get_player_action(currentPlayer->name);
    apply_action(currentPlayer, opponent, action, turn);
}