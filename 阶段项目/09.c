#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// 防止头文件重复包含
#ifndef GAME_H
#define GAME_H

#define MAX_HEALTH 100
#define MAX_PLAYERS 10 // 假设最多支持 10 个玩家
#define MAX_CHARACTERS_IN_FILE 100 // 假设文本文件中最多 100 个字符（可根据实际情况调整）

// 玩家结构体
// 在 Player 结构体中添加基础攻击力属性
typedef struct
{
    char name[50];
    int health;
    int last_special1_turn;
    int last_special2_turn;
    int base_attack_power; // 基础攻击力
} Player;

// 玩家行为枚举
typedef enum
{
    ATTACK,
    DEFEND,
    SPECIAL1,
    SPECIAL2
} Action;

// 函数声明
void print_menu();
Action get_player_action(char *player_name);
void apply_action(Player *currentPlayer, Player *opponent, Action action, int turn);
void print_status(Player *player, int turn);
void player_turn(Player *currentPlayer, Player *opponent, int turn);
void main_menu();
void add_player();
void delete_player();
void view_players();
void draw_player_from_file();
int validate_input(char *choice_str);

Player players[MAX_PLAYERS]; // 存储所有玩家的数组
int num_players = 0;         // 当前玩家数量

#endif

// 主函数
int main()
{
    srand(time(NULL)); // 初始化随机数种子

    // 主循环，显示主菜单并根据用户选择执行相应操作
    while (1)
    {
        main_menu();
        char choice[10];
        printf("请输入你的选择：");
        fgets(choice, sizeof(choice), stdin);
        int selected_option = validate_input(choice);

        switch (selected_option)
        {
        case 1:
            // 开始游戏
            if (num_players < 2)
            {
                printf("至少需要 2 个玩家才能开始游戏。\n");
            }
            else
            {
                // 这里假设抽取到的两个玩家的索引分别存储在 selected_player1_index 和 selected_player2_index
                int selected_player1_index, selected_player2_index;
                // 这里可以添加逻辑从某个数据结构中获取已抽取到的玩家索引，这里先简单假设它们是固定的两个索引
                selected_player1_index = 0;
                selected_player2_index = 1;

                int turn = 0;
                while (1)
                {
                    printf("\n=== 回合 %d ===\n", ++turn);

                    // 玩家1行动
                    player_turn(&players[selected_player1_index], &players[selected_player2_index], turn);

                    // 玩家2行动
                    player_turn(&players[selected_player2_index], &players[selected_player1_index], turn);

                    // 检查是否有玩家生命值小于等于 0
                    int alive_players = 0;
                    for (int i = 0; i < num_players; i++)
                    {
                        if (players[i].health > 0)
                        {
                            alive_players++;
                        }
                    }

                    if (alive_players == 1)
                    {
                        // 只有一个玩家存活，游戏结束
                        for (int i = 0; i < num_players; i++)
                        {
                            if (players[i].health > 0)
                            {
                                printf("%s 胜利了！\n", players[i].name);
                                break;
                            }
                        }
                        break;
                    }
                    else if (alive_players == 0)
                    {
                        // 所有玩家都死亡，游戏平局
                        printf("游戏平局！\n");
                        break;
                    }

                    // 打印状态
                    for (int i = 0; i < num_players; i++)
                    {
                        print_status(&players[i], turn);
                    }
                }
            }
            break;
        case 2:
            add_player();
            break;
        case 3:
            delete_player();
            break;
        case 4:
            view_players();
            break;
        case 5:
            draw_player_from_file();
            break;
        case 6:
            printf("退出游戏。\n");
            return 0;
        default:
            printf("无效的选择，请重新输入。\n");
        }
    }

    return 0;
}

// 验证用户输入是否为有效数字选项
int validate_input(char *choice_str)
{
    int choice;
    if (sscanf(choice_str, "%d", &choice) == 1 && (choice >= 1 && choice <= 6))
    {
        return choice;
    }
    else
    {
        return -1; // 表示无效输入
    }
}

void print_menu()
{
    printf("1. \033[31m攻击\033[0m\n");
    printf("2. \033[34m防御/反击\033[0m\n");
    printf("3. \033[32m特殊技能(恢复)\033[0m\n");
    printf("4. \033[35m特殊技能(大招)\033[0m\n");
    printf("请选择你的行动(1-4):");
}

Action get_player_action(char *player_name)
{
    char input[10];
    int choice;
    do
    {
        printf("%s,请输入你的行动(1-4):", player_name);
        fgets(input, sizeof(input), stdin);
        if (sscanf(input, "%d", &choice)!= 1)
        {
            choice = 0; // 确保无效输入时进入循环
        }
    } while (choice < 1 || choice > 4);
    return choice - 1;
}

void apply_action(Player *currentPlayer, Player *opponent, Action action, int turn)
{
    int attackDamage;
    switch (action)
    {
    case ATTACK:
        // 攻击伤害考虑基础攻击力和一定波动范围
        attackDamage = rand() % 5 + currentPlayer->base_attack_power;
        opponent->health -= attackDamage;
        break;
    case DEFEND:
        // 防御时减少受到的伤害，有 30%几率反击
        if (rand() % 100 < 50)
        {
            int counterDamage = rand() % 30 + 5;
            opponent->health -= counterDamage;
        }
        break;
    case SPECIAL1:
        // 特殊技能（恢复）每 4 回合才能使用一次
        if (turn - currentPlayer->last_special1_turn >= 4)
        {
            currentPlayer->health += 20;
            if (currentPlayer->health > MAX_HEALTH)
            {
                currentPlayer->health = MAX_HEALTH;
            }
            currentPlayer->last_special1_turn = turn;
        }
        else
        {
            printf("特殊技能（恢复）还不能使用，还需 %d 回合。\n", 4 - (turn - currentPlayer->last_special1_turn));
        }
        break;
    case SPECIAL2:
        // 特殊技能（大招）每 4 回合才能使用一次
        if (turn - currentPlayer->last_special2_turn >= 4)
        {
            opponent->health -= 20;
            currentPlayer->last_special2_turn = turn;
        }
        else
        {
            printf("特殊技能（大招）还不能使用，还需 %d 回合。\n", 4 - (turn - currentPlayer->last_special2_turn));
        }
        break;
    }
}

void print_status(Player *player, int turn)
{
    printf("%s 当前生命值：\033[31m%d\033[0m\n", player->name, player->health);
    // 显示特殊技能（恢复）冷却时间
    if (turn - player->last_special1_turn < 4)
    {
        printf("%s 的特殊技能（恢复）还需 %d 回合冷却完毕。\n", player->name, 4 - (turn - player->last_special1_turn));
    }
    // 显示特殊技能（大招）冷却时间
    if (turn - player->last_special2_turn < 4)
    {
        printf("%s 的特殊技能（大招）还需 %d 回合冷却完毕。\n", player->name, 4 - (turn - player->last_special2_turn));
    }
}

void player_turn(Player *currentPlayer, Player *opponent, int turn)
{
    // 显示回合信息和当前玩家信息
    printf("%s 的回合：\n", currentPlayer->name);
    print_menu();
    Action action = get_player_action(currentPlayer->name);
    apply_action(currentPlayer, opponent, action, turn);
    print_status(currentPlayer, turn);
}

// 主菜单函数
void main_menu()
{
    printf("\n===== 游戏主菜单 =====\n");
    printf("1. 开始游戏\n");
    printf("2. 增加角色\n");
    printf("3. 删除角色\n");
    printf("4. 查看角色\n");
    printf("5. 从文本中抽取角色（随机选取一个角色进行特殊操作等，可自行定义）\n");
    printf("6. 退出游戏\n");
}

// 从文本文件中抽取角色函数
void draw_player_from_file()
{
    FILE *file = fopen("name.txt", "r");
    if (file == NULL)
    {
        printf("无法打开文件 name.txt。\n");
        return;
    }

    char characters[MAX_CHARACTERS_IN_FILE];
    if (fgets(characters, MAX_CHARACTERS_IN_FILE, file) == NULL)
    {
        printf("文件为空。\n");
        fclose(file);
        return;
    }

    // 关闭文件
    fclose(file);

    // 这里假设文本中的每个字符代表一个“玩家”（这只是一个简单示例，实际情况可能更复杂）
    int num_characters = strlen(characters);
    if (num_characters == 0)
    {
        printf("文本中没有可抽取的角色。\n");
        return;
    }

    int random_index1 = rand() % num_characters;
    int random_index2;
    do
    {
        random_index2 = rand() % num_characters;
    } while (random_index2 == random_index1);

    printf("\n===== 抽取的玩家信息 =====\n");
    printf("玩家 1: %c\n", characters[random_index1]);
    printf("玩家 2: %c\n", characters[random_index2]);
}

// 删除角色函数
void delete_player()
{
    if (num_players == 0)
    {
        printf("没有可删除的玩家。\n");
        return;
    }
    printf("请输入要删除的玩家的名字：");
    char target_name[50];
    fgets(target_name, sizeof(target_name), stdin);
    // 去除换行符
    target_name[strcspn(target_name, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < num_players; i++)
    {
        if (strcmp(players[i].name, target_name) == 0)
        {
            found = 1;
            // 将后面的玩家向前移动一位来覆盖要删除的玩家
            for (int j = i; j < num_players - 1; j++)
            {
                players[j] = players[j + 1];
            }
            num_players--;
            printf("玩家 %s 已成功删除。\n", target_name);
            break;
        }
    }
    if (!found)
    {
        printf("未找到名为 %s 的玩家。\n", target_name);
    }
}

// 查看角色函数
void view_players()
{
    if (num_players == 0)
    {
        printf("没有玩家可查看。\n");
    }
    else
    {
        printf("\n===== 玩家列表 =====\n");
        for (int i = 0; i < num_players; i++)
        {
            printf("玩家 %s：生命值 %d，基础攻击力 %d\n", players[i].name, players[i].health, players[i].base_attack_power);
        }
    }
}