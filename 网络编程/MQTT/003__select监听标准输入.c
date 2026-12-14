#include <stdio.h>
#include <sys/select.h>
#include <unistd.h>

int main(void)
{
    // 1、清空监听集合(清空监狱)
    fd_set set;         // 监听集合(监狱)
    FD_ZERO(&set);

    // 2、将标准输入加入到监听集合中(抓0到监狱set里)
    FD_SET(0, &set);

    // 3、调用select函数开始监听集合(狱长监视0)
    while(1)
    {
        printf("正在监听中.........\n");
        int ret = select(0+1, &set, NULL, NULL, NULL);
        if(ret > 0)
        {
            printf("有活跃描述符！赶紧处理\n");

            // 判断0是否为活跃描述符
            if(FD_ISSET(0, &set))
            {

               // 把0号描述符的 数据全部读取出来
                char buf[1024] = {0};
                read(0, buf, 1024);
                printf("正在处理0号描述符: %s\n", buf);
            }
        }


    }
}

