#include <stdio.h>


int main(int argc,char **argv)
{
    FILE *fp=fopen("1.txt","w");

    if(fp==NULL)
    {

        perror("fopen");
        return -1;
    }

    printf("fopen 1.txt suceess\n");

    //打印出文件描述符
    printf("fileno=%d\n",fp->_fileno);


    //关闭文件
    fclose(fp);

    return 0;


}