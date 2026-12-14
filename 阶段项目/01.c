// #include <stdio.h>
// #include <stdlib.h>
// #include <time.h>
// #include <unistd.h>

// int main()
// {
//     //char *p[] = {"龙涛","妲己","孙悟空","韩信","狄仁杰","程咬金","武则天","庄周","铠"};


//     srand((unsigned)time(NULL));

//     int num = sizeof(p) / sizeof(p[0]);

//     // 遍历数组并打印每个元素，使其闪烁
//     for (int i = 0; i < 60; i++)
//     {

//         system("clear");
//         int index = rand() % num;
//         printf("%s\n", p[index]);
//         int delay = 50000;
//         usleep(delay);
//         system("clear");
//     }

//     int index = rand() % num;
//     printf("恭喜你抽到了%s。\n", p[index]);


//     return 0;
// }



#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_NAMES 100  // 假设最多读取100个名字

int main() {
    FILE *file;
    char filename[] = "name.txt";
    char names[MAX_NAMES][100];  // 存储从文件中读取的名字列表
    int num_names = 0;  // 记录实际读取到的名字数量

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\
");
        return 1;
    }

    // 读取文件中的名字列表
    while (fgets(names[num_names], sizeof(names[0]), file)) {
        // 去除每个名字末尾的换行符
        names[num_names][strcspn(names[num_names], "\n")] = '\0';
        num_names++;
        if (num_names >= MAX_NAMES) {
            printf("Max number of names exceeded.");
            break;
        }
    }
        // 遍历数组并打印每个元素，使其闪烁
    for (int i = 0; i < 60; i++)
    {

        system("clear");
        int index = rand() % num_names;
        printf("%s\n", names[index]);
        int delay = 50000;
        usleep(delay);
        system("clear");
    }

    fclose(file);

    srand((unsigned)time(NULL));

    // 随机选择一个名字并输出
    int index = rand() % num_names;
    printf("恭喜你抽到了%s。\n", names[index]);

    return 0;
}
