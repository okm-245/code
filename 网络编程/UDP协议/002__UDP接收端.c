#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

int main(void)
{
    // 1.创建UDP对象
    int udp_socket = socket(AF_INET, SOCK_DGRAM, 0);

    // 2.设置目标地址
    struct sockaddr_in dest_addr;
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(8888);
    // dest_addr.sin_addr.s_addr = inet_addr("192.168.44.8");  // 设置IP地址为192.168.44.8，只绑定1个IP地址 
    dest_addr.sin_addr.s_addr = INADDR_ANY;                    // 绑定当前系统的所有IP地址

    if (bind(udp_socket, (struct sockaddr *)&dest_addr, sizeof(dest_addr)) < 0)
    {
        perror("绑定接收端失败:\n");
        return -2;
    }
    else 
    {
        printf("绑定接收端成功\n");
    }

    // 3、等待发送端的发送数据
    while(1)
    {
    printf("等待发送端的发送数据.......\n");
    char buf[1024] = {0};
    int size = recvfrom(udp_socket, buf, 1024, 0, NULL, NULL);
    printf("接收到的数据大小 %d  内容:%s\n", size, buf);           
    if(strcmp(buf, "exit") == 0)
            break;
    }

    return 0;
}