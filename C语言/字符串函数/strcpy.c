#include <string.h>
#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
    char p[64] = "hello";
    char buf[] = "Hello Teacher.Wen";
    /*strcpy and strncpy字符串拷贝*/
    // strcpy(p,"Hello");
    // printf("p:%s\n",p);

    // strncpy(p,"Hello",2);
    // printf("p:%s\n",p);

    /*memcpy内存拷贝 and memccpy*/
    // memcpy(p,buf,10);
    // printf("p:%s\n",p);
    // memcpy(p,buf,'o',18);
    // printf("p:%s\n",p);

    /*字符串比较strcmp*/
    // char *s1 = "hello gec\n";
    // char *s2 = "hello ged\n";

    // int ret = strcmp(s1, s2);

    // printf("ret=%d\n", ret);

    // if (strcmp(s1, s2) == 0)
    // {
    //     printf("same\n");
    // }
    // else
    // {
    //     printf("is not same\n");
    // }

    /*字符串查找strstr*/
    // char b[2] = "o" ;
    // char *c=strstr(buf, b);
    // if (c)
    // {
    //     printf("c=%s\n", c);
    // }

    /*内存比较memcmp*/
    //    int memcmp(p,buf,4);
    //     if (memcmp(p, buf) == 0)
    //     {
    //         printf("same\n");
    //     }
    //     else
    //     {
    //         printf("is not same\n");
    //     }

    /*计算字符串的长度*/
    // size_t strlen(buf);


    /*strtok 分割字符串*/
    // char s1[] = "DATE SET-2022-7-27-3\n";
    // char *p = NULL;
    // p = strtok(s1, "-");
    // printf("p=%s\n", p);
    // while (p = strtok(NULL, "-"))
    // {
    //     printf("p=%s\n", p);
    // }

    return 0;
}
