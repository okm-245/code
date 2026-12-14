#include <stdio.h>  
#include <stdlib.h>  
#include <time.h>  
  
// 假设这是王者荣耀中的一些对抗路英雄  
char* heroes[] = {  
    "亚瑟",  
    "吕布",  
    "铠",  
    "花木兰",  
    "关羽",  
    "达摩",  
    "孙策",  
    "狂铁",  
    "白起",  
    "夏侯惇"  
};  
  
// 英雄数量  
#define NUM_HEROES (sizeof(heroes) / sizeof(heroes[0]))  
  
int main() {  
    // 初始化随机数种子  
    srand((unsigned)time(NULL));  
  
    // 生成一个0到NUM_HEROES-1之间的随机数  
    int index = rand() % NUM_HEROES;  
  
    // 打印随机选中的英雄  
    printf("你随机抽取的对抗路英雄是：%s\n", heroes[index]);  
  
    return 0;  
}