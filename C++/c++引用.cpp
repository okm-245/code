#include <iostream>
using namespace std;



int main()
{
    int  a=45;
    int  &b=a;  //我定义了一个引用b，b指向a
               
    float a=56.5;
    float &b=a;
    struct student a={"张三",18};
    struct student &b=a;
    int a=89; 

    int *p=&a;
    int *&b=p;  //定义了指向p的引用
    char  buf[10]="hello";
    char *q=buf;
    char *&b=q;

    int buf[10];  //类型  int[10]
    typedef    int array[10];
    array &b=buf;
    return 0;
}
