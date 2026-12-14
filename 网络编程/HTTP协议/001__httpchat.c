#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main(void)
{
    while(1)
    {
        // 1.创建一个tcp 客户端对象
        int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);

        // 2.连接 http 服务器
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(80); // 端口是默认 80
        // 42.192.160.185 青云客机器人http服务器地址
        server_addr.sin_addr.s_addr = inet_addr("42.192.160.185"); // http服务器ip地址 ，ping 一下即可
        int ret = connect(tcp_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
        if (ret < 0)
        {
            perror("connect");
            return 0;
        }
        else
        {
            printf("连接http服务器成功\n");
        }


        // 重点设计http 请求协议
        // http://api.qingyunke.com  /api.php?key=free&appid=0&msg=你好
        char http_request[2048]   = {0};
        char chat_buf[1024]       = {0};
        
        printf("请输入要问的问题: \n");
        scanf("%s", chat_buf);
        sprintf(http_request, "GET /api.php?key=free&appid=0&msg=%s HTTP/1.1\r\nHost:api.qingyunke.com\r\n\r\n", chat_buf);
    
        // 3.发送http 请求
        write(tcp_socket, http_request, strlen(http_request));

        // 4.读取http 服务器应答数据
        char buf[4096] = {0};
        read(tcp_socket, buf, sizeof(buf));

        // 5.打印应答数据
        printf("服务器应答数据：%s\n", buf);

        // 6.关闭socket
        close(tcp_socket);

    }
}