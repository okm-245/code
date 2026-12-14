#include <stdio.h>
#include <sys/types.h>         
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <stdio.h>
#include <sys/select.h>
#include <unistd.h>

int main(void)
{
    // 1.创建 UDP 对象
    int udp_socket = socket(AF_INET, SOCK_DGRAM, 0);

    // 2.设置自己地址和端口号，并绑定
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(6666);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(udp_socket, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("绑定接收端失败:\n");
        return -2;
    }
    else
    {
        printf("绑定接收端成功\n");
    }

    // 3.设置目标地址
    struct sockaddr_in dest_addr;
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(8888);
    dest_addr.sin_addr.s_addr = inet_addr("192.168.44.161");

    // 4.使用 select 进行多路复用
    fd_set readfds;
    int max_fd = udp_socket;

    while (1)
    {
        FD_ZERO(&readfds);
        FD_SET(udp_socket, &readfds);
        FD_SET(0, &readfds); // 添加标准输入到监听集合

        printf("正在监听中.........\n");
        int ret = select(max_fd + 1, &readfds, NULL, NULL, NULL);

        if (ret > 0)
        {
            printf("有活跃描述符！赶紧处理\n");

            // 判断标准输入是否活跃
            if (FD_ISSET(0, &readfds))
            {
                // 读取标准输入的数据
                char buf[1024] = {0};
                scanf("%s", buf);

                // 发送数据到目标地址
                int size = sendto(udp_socket, buf, strlen(buf), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
                printf("发送数据包的大小：%d\n", size);
            }

            // 判断 UDP 套接字是否活跃
            if (FD_ISSET(udp_socket, &readfds))
            {
                // 读取 UDP 数据
                char buf[1024] = {0};
                socklen_t addr_len = sizeof(struct sockaddr_in);
                int n = recvfrom(udp_socket, buf, 1024, 0, (struct sockaddr *)&addr, &addr_len);
                if (n > 0)
                {
                    printf("UDP 客户端网络数据: %s\n", buf);
                }
            }
        }
    }

    close(udp_socket);

    return 0;
}