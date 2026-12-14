#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <unistd.h>

int main(void)
{
    // 1、创建 UDP 通信对象
    int udp_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_socket < 0)
    {
        perror("创建 UDP 客户端通信对象失败!\n");
        return -1;
    }

    // 2、设置本地地址信息并绑定
    struct sockaddr_in local_addr;
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(8888);
    local_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(udp_socket, (struct sockaddr *)&local_addr, sizeof(local_addr)) < 0)
    {
        perror("绑定 UDP 套接字失败!\n");
        return -2;
    }

    // 3、设置目标地址信息（调试助手地址）
    struct sockaddr_in dest_addr;
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(8888);
    dest_addr.sin_addr.s_addr = inet_addr("192.168.44.159");

    // 4、调用 select 函数开始监听集合
    while (1)
    {
        // 5、清空监听集合
        fd_set set;
        FD_ZERO(&set);

        // 6、将标准输入、网络标识符加入到监听集合中
        FD_SET(0, &set);
        FD_SET(udp_socket, &set);

        printf("正在监听中.........\n");
        int ret = select(udp_socket + 1, &set, NULL, NULL, NULL);
        if (ret > 0)
        {
            printf("有活跃描述符！赶紧处理\n");

            // 判断 0 是否为活跃描述符
            if (FD_ISSET(0, &set))
            {
                // 读取标准输入的数据
                char buf[1024] = {0};
                read(0, buf, 1024);

                // 将标准输入数据发送到调试助手
                sendto(udp_socket, buf, strlen(buf), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
                printf("标准输入数据: %s\n", buf);
            }

            // 判断 udp_socket 是否为活跃描述符
            if (FD_ISSET(udp_socket, &set))
            {
                // 读取 UDP 数据
                char buf[1024] = {0};
                socklen_t addr_len = sizeof(struct sockaddr_in);
                int n = recvfrom(udp_socket, buf, 1024, 0, NULL, NULL);
                if (n > 0)
                {
                    printf("UDP 客户端网络数据: %s\n", buf);
                }
            }
        }
    }

    // 关闭 UDP 套接字
    close(udp_socket);

    return 0;
}