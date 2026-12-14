#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc,char **argv)
{
    int a;
#if 0
    //先获取当前文件的属性信息
    int sta =fcntl(0,F_GETFL);

    //在原有的基础上设置标准输入为非阻塞
    sta |=O_NONBLOCK;

    //把配置好的属性信息设置回写到文件中
    fcntl(0,F_SETFL,sta);
#endif
    int cnt=0;

    while(1)
    {

        int ret = scanf("%d",&a);

        if(ret!=1)
        {
            cnt++;
            if(cnt == 0x1000)
            {
                printf("等待花儿都谢了...\n");
                break;

            }
        }
        
        printf("a=%d\n",a);

    }
    return 0;
}