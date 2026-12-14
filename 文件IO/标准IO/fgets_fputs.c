#include <stdio.h>
#include <string.h>
int main(int argc, char **argv)
{
    FILE *fp = fopen("1.txt", "r+");

    if (fp == NULL)
    {

        perror("fopen");
        return -1;
    }

    printf("fopen 1.txt suceess\n");

    fputs("hello teacher.wen\n",fp);
    fputs("hello guangzhou\n",fp);

    //重新定位读写文件，将文件光标定位到文件的头部
    fseek(fp,0,SEEK_SET);

    //按行来获取数据
    char buf[256]={0};
    char *p=fgets(buf,sizeof(buf)-1,fp);
    printf("read:%s\n",p);

    memset(buf,0,sizeof(buf));
    p=fgets(buf,sizeof(buf)-1,fp);
    printf("read:%s\n",p);

    // 关闭文件
    fclose(fp);

    return 0;
}