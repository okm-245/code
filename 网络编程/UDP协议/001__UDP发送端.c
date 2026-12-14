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
    dest_addr.sin_addr.s_addr = inet_addr("192.168.44.161");
    

    // 3.发送UDP 数据包
    while(1)
    {
        printf("请输入发送给接收端的数据：\n");
        char buf[1024] = {0};
        scanf("%s", buf);
        int size = sendto(udp_socket, buf, strlen(buf), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
        printf("发送数据包的大小：%d\n", size);
        if(strcmp(buf, "exit") == 0)
            break;

    }
    return 0;
}