#include <stdio.h>
#include <stdint.h>

typedef struct student
{
    const char *name;
    uint8_t age;
    uint8_t height;
    uint8_t weight;
}student_t,*pstudent_t;
struct class
{
    const char *name;
    uint8_t total;
    struct student stu[3];
};
int main()
{
    int i;
    struct class cls =
        {
            .name = "GZ2437",
            .total = 3,
            .stu =
                {
                    [0] = {"Kate", 17, 172, 75},
                    [1] = {"Mike", 17, 172, 75},
                    [2] = {"TWon", 18, 173, 76},
                }};
    printf("class name = %s\n", cls.name);
    printf("class total = %d\n", cls.total);
    // for (i = 0; i < 3; i++)
    // {
    //     printf("[%d]%s %d %d %d \n", i, cls.stu[i].name, cls.stu[i].age, cls.stu[i].height, cls.stu[i].weight);
    // }
    student_t stu;
    pstudent_t pstu;
    pstu = &stu;
    for (i = 0; i < 3; i++)
    {
        
        printf("[%d]%s %d %d %d \n", i, pstu->name, pstu->age, pstu->height, pstu->weight);
   
        pstu++;
    }  
    return 0;
}