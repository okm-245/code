#include <stdio.h>
#include <sys/types.h>         
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>

// 发送信息线程函数
void* send_msg(void *arg)    
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());    

    // 2、接收来自创建线程函数的参数,并将其强转为原来的类型
    int *new_socket = (int*)arg;    

    // 3、发送信息
    while (1)
    {
        char buf[1024]  = {0};
        printf("请输入要发送给客户端的信息：\n");
        scanf("%s", buf);
        write(*new_socket, buf, strlen(buf));

        if(strcmp(buf, "exit") == 0)
            break;
    }
    
    // 4、退出本线程
    pthread_exit(NULL); 
}

// 主函数
int main(int argc, char const *argv[])
{
    // 1、创建TCP服务器通信对象(a、拥有了一部手机)
    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (tcp_socket < 0)
    {
        perror("创建TCP服务器通信对象失败!\n");
        return -1;
    }

    // 2、绑定信息(b、填写自己的信息，并插卡)
    struct sockaddr_in addr;                              // 创建一个服务器地址结构体
    addr.sin_family = AF_INET;                            // 设置地址族为IPv4
    addr.sin_port   = htons(8888);                        // 设置端口号为8888
    // addr.sin_addr.s_addr = inet_addr("192.168.44.8");  // 设置IP地址为192.168.44.8，只绑定1个IP地址 
    addr.sin_addr.s_addr = INADDR_ANY;                    // 绑定当前系统的所有IP地址

    if (bind(tcp_socket, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("绑定服务器失败:\n");
        return -2;
    }
    else 
    {
        printf("绑定服务器成功\n");
    }

    // 3、监听(c、等待其它人，打电话给自己)
    if(listen(tcp_socket, 10) < 0)
    {
        perror("监听失败!\n");
        return -3;
    }

    // 4、接收客户端的链接请求(d、是否接通这个10个人之中一个人的电话)
    int new_socket = 0;
    while (1)
    {
        printf("等待客户端的链接中!\n");
        new_socket =  accept(tcp_socket, NULL, NULL);
        if(new_socket < 0)
        {
            perror("接收信息失败!\n");
            return -4;
        }
        else
        {
            printf("新的客户端链接成功\n");

            // 创建发送信息的线程函数
            pthread_t send_msg_tid;
            pthread_create(&send_msg_tid, NULL, send_msg, (void*)&new_socket);
        }


        // 5、读取来自客户端发来的信息(e、开始聊天)
        while (1)
        {
            char buf[1024] = {0};
            read(new_socket, buf, sizeof(buf));
            printf("从客户端接收过来的信息为： %s\n", buf);

            if(strcmp(buf, "exit") == 0)
                break;
        }
        
    }
    
    // 6、关闭通信(f、挂掉电话)
    close(tcp_socket);
    close(new_socket);

}