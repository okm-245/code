#include <iostream>
using namespace std;

struct student
{
    char name[20];
    int age;
    float weight;
};
enum MIC { Open , Stop , Run  , Close } ;
int main()
{
    int a;
    char b='b';
    char c[10]="gec";
    struct student stu={"ooo",8,250.00};
    
    cout<<"姓名："<<stu.name<<endl;
    cout<<"年龄："<<stu.age<<endl;
    cout<<"a地址:"<<&a<<endl;

    /*cout遇到char *默认当成字符串处理，如需打印插入*地址，需要强制转换类型*/
    cout <<"b地址:"<<(int *)&b<<endl;
    printf("b地址:%p\n",&b);
    cout<<"c地址:"<<(float *)c<<endl;
    printf("c地址:%p\n",c);
    cout<<"c地址:"<<&c<<endl;

    return 0;
}
