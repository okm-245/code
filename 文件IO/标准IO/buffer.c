#include <stdio.h>
#include <unistd.h>
#include<string.h>

char buf[BUFSIZ];

int main(int argc, char **argv)
{   // 标准输出（行缓冲）遇到“\n”立即输出
    // fprintf(stdout, "abcd");
    // sleep(3);

    // //标准出错输出信息（不缓冲）
    // fprintf(stderr,"1234");
    // sleep(3);

    FILE*fp=fopen("test.txt","w+");
    memset(buf,'a',sizeof buf);

    //普通文件是全缓冲
    //fputs("abcd",fp);
    
    fputs(buf,fp);


    //强制冲洗
    //fflush(fp);


    sleep(3);

    return 0;
}