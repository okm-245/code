#include <stdio.h>
// 包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
       char file_name[64] =  "NAME:TeacherWen.txt,SIZE:256";
    int file_size = 0;
    scanf("NAME:%[^,],SIZE:%d", file_name, &file_size);
    printf("file_name:%s,file_size:%d\n", file_name, file_size);

}
