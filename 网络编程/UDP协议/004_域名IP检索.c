#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

// 在线描述数组
int socket_arry[100] = {0};
// 在线人数
int online = 0;

void *send_thread(void *arg)
{
    while (1)
    {
        int n = 0;
        printf("1.显示在线用户 2.发送给在线用户");

        scanf("%d", &n);
        if (n == 1)
        {
            for (int i = 0; i < online; i++)
            {
                printf("%d\t", socket_arry[i]); // 打印描述符

                // 通过描述符获取对方的地址 信息
                struct sockaddr_in addr;
                int len = sizeof(addr);
                getpeername(socket_arry[i], (struct sockaddr *)&addr, &len);

                // 转换
                char *ip = inet_ntoa(addr.sin_addr);
                int port = ntohs(addr.sin_port);

                printf("%s:%d\n", ip, port);
            }
        }

        if (n == 2)
        {
            printf("请输入要发送IP:");
            char input_ip[32];
            scanf("%s", input_ip);

            // 通过IP找到对应的描述符
            for (int i = 0; i < online; i++)
            {
                // 通过描述符获取对方的地址 信息
                struct sockaddr_in addr;
                int len = sizeof(addr);
                getpeername(socket_arry[i], (struct sockaddr *)&addr, &len);

                // 转换
                char *ip = inet_ntoa(addr.sin_addr);
                if (strstr(ip, input_ip)) // 找到IP
                { 
                    write(socket_arry[i], "hello", 5);
                }
            }
        }
    }
}

int main(void)
{
    // 1.创建服务器对象
    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0); // 创建TCP对象

    // 2.绑定服务器地址信息
    struct sockaddr_in addr;           // 创建一个服务器地址结构体
    addr.sin_family = AF_INET;         // 设置地址族为IPv4
    addr.sin_port = htons(8888);       // 设置端口号为8888
                                       // addr.sin_addr.s_addr = inet_addr("172.23.125.88"); // 设置IP地址为172.23.125.88
    addr.sin_addr.s_addr = INADDR_ANY; // 绑定当前系统的所有IP地址

    // 2.绑定服务器
    if (bind(tcp_socket, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("绑定服务器失败:\n");
        return 1;
    }
    else
    {
        printf("绑定服务器成功\n");
    }

    // 3.设置为监听模式
    if (listen(tcp_socket, 5) < 0)
    {
        perror("监听失败:\n");
        return 1;
    }
    else
    {
        printf("监听成功\n");
    }

    // 开启一个线程
    pthread_t tid;
    pthread_create(&tid, NULL, send_thread, NULL);

    while (1) // 主线程,负责接收客户端链接请求
    {
        // 4.等待接收客户端链接请求
        printf("等待客户端连接\n");
        socket_arry[online] = accept(tcp_socket, NULL, NULL);
        online++; // 在线数增加
    }
}