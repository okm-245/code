#include <stdio.h>
#include <string.h>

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

    //向文件写入数据
    char *msg="hello teacher.wen";

#if 1
    //数据块大小为字符串长度，块的个数为1块，推荐使用
    fwrite(msg,strlen(msg),1,fp);
#else
    //数据块大小为1个字节，块的个数字符串长度，不推荐使用，效率低
    fwrite(msg,strlen(msg),1,fp);


#endif

    //关闭文件
    fclose(fp);

    return 0;


}