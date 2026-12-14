#include <stdio.h>
#include <sys/types.h>         
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <string.h>

// 接收信息线程函数
void* recv_msg(void *arg)    
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());    

    // 2、接收来自创建线程函数的参数,并将其强转为原来的类型
    int *tcp_socket = (int*)arg;    

    // 3、开始接收来自服务器的信息
    while (1)
    {
        // 接收信息
        char buf[1024]  = {0};
        read(*tcp_socket, buf, sizeof(buf));
        printf("从接收端接收到的信息为：%s\n", buf);

        if(strcmp(buf, "exit") == 0)
            break;
    }
    
    // 4、退出本线程
    pthread_exit(NULL); 
}


// 主函数
int main(void)
{
    // 1.创建UDP对象
    int udp_socket = socket(AF_INET, SOCK_DGRAM, 0);

    // 2.设置自己地址和端口号，并绑定
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(6666);
    // addr.sin_addr.s_addr = inet_addr("192.168.44.8");  // 设置IP地址为192.168.44.8，只绑定1个IP地址 
    addr.sin_addr.s_addr = INADDR_ANY;                    // 绑定当前系统的所有IP地址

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

    // 3、开一个线程用来接收UDP数据包(子线程：接收数据)
    pthread_t recv_msg_tid;
    pthread_create(&recv_msg_tid, NULL, recv_msg, (void*)&udp_socket);


    // 4、发送UDP数据包(主线程：发送数据)
    while (1)
    {
        printf("请输入发送给接收端的数据：\n");
        char buf[1024] = {0};
        scanf("%s", buf);
        int size = sendto(udp_socket, buf, strlen(buf), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
        printf("发送数据包的大小：%d\n", size);
    }


    return 0;
}