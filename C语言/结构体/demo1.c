#include<stdio.h>
#include<string.h>
struct student
{
    char name[50];
    int rollNo;
    float cgpa;
};
int main ()
{
    struct student students[3]={
        [0]={.name="赵一",.age=101,.cgpa=3.7},
        [1]={.name="钱二",.age=102,.cgpa=3.8},
        [2]={.name="孙三",.age=103,.cgpa=3.9},
        // {"赵一",101,3.7},
        // {"钱二",102,3.8},
        // {"孙三",103,3.9},
    };
    for (int i=0;i<3;i++)
    {
        printf ("student %d: name:%s,rollNo:%d,cgpa:%.2f\n",i + 1, students[i].name, students[i].rollNo, students[i].cgpa);

    } 
    return 0;
}