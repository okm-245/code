#include <stdio.h>
#include <string.h>

int main(int argc,char **argv)
{
    FILE *fp=fopen("1.txt","r");

    if(fp==NULL)
    {

        perror("fopen");
        return -1;
    }

    printf("fopen 1.txt suceess\n");

    char buf[32]={0};

    //从文件读取数据，每块16字节，读取2块
    int n=fread(buf,16,2,fp);

    //从文件读取数据，每块1字节，读取32块，可以使用这种方法求出文件的大小
    int n=fread(buf,1,32,fp);


    //从文件读取数据，每块32字节，读取1块
    //int n=fread(buf,32,1,fp);

    printf("n=%d\n",n);

    printf("buf:%s\n",buf);

    //关闭文件
    fclose(fp);

    return 0;


}