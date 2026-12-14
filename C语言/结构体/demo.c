#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用
#include<string.h>
/*主函数，是程序入口*/
struct student
{
    char *name;
    int age;
    float weight;
};
int main(int argc, char *argv[])
{
    struct student stu={"sblongtao",8,250.00};
    

    printf("name:%s\n",stu.name);
    printf("age:%d\n",stu.age);
    printf("weight:%f\n",stu.weight);
   
    return 0;
}