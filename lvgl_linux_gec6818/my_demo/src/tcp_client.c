#include "tcp_client.h"
#include "my_image.h"

int tcp_socket;

// 1、tcp客户端初始化
int TCP_CLIENT_Init(void)   
{
    // 1、创建TCP客户端通信对象(a、拥有了一部手机)
    tcp_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (tcp_socket < 0)
    {
        perror("创建TCP客户端通信对象失败!\n");
        return -1;
    }

    // 2、绑定信息(b、填写自己的信息)(可以不写, 系统会自动设置)


    // 3、填写服务器的信息(c、输入女朋友的电话信息)
    // struct sockaddr *addr : 旧地址结构体，已经废弃掉了
    struct sockaddr_in addr;   
    addr.sin_family = AF_INET;                             // 设置地址族为IPv4
    addr.sin_port   = htons(8888);                         // 设置端口号8888
    addr.sin_addr.s_addr = inet_addr("116.62.62.83");      // 设置IP地址为192.168.44.8 

    // 4、链接服务器(d、打电话给女朋友)
    if (connect(tcp_socket, (struct sockaddr *)&addr, sizeof(addr)) < 0) 
    {
        perror("连接服务器失败:\n");
        return -2;
    }
    else 
    {
        printf("连接服务器成功\n");

        // 创建发送信息的线程函数
        pthread_t TCP_CLIENT_SendMsg_tid;
        pthread_create(&TCP_CLIENT_SendMsg_tid, NULL, TCP_CLIENT_SendMsg, NULL);

        // 创建接收信息的线程函数
        pthread_t TCP_CLIENT_RecvMsg_tid;
        pthread_create(&TCP_CLIENT_RecvMsg_tid, NULL, TCP_CLIENT_RecvMsg, NULL);   
    }
    
    return 0;
}

// 2、tcp接收信息线程
void* TCP_CLIENT_RecvMsg(void *arg)    
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());    

    // 2、接收来自创建线程函数的参数,并将其强转为原来的类型
    // int *tcp_socket = (int*)arg;    

    // 3、开始接收来自服务器的信息
    while (1)
    {
        // 接收信息
        char buf[1024]  = {0};
        read(tcp_socket, buf, sizeof(buf));
        printf("从服务器接收到的信息为：%s\n", buf);
        
        if(strcmp(buf, "1") == 0)
            MY_IMAGE_img_1();
        else if(strcmp(buf, "2") == 0)
            MY_IMAGE_img_2();

        if(strcmp(buf, "exit") == 0)
            break;

        
    }
    
    // 4、退出本线程
    pthread_exit(NULL); 

    // 5、关闭通信
    close(tcp_socket);
}


// 3、tcp发送信息线程
void* TCP_CLIENT_SendMsg(void *arg)   
{
    
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());    

    // 2、接收来自创建线程函数的参数,并将其强转为原来的类型
    // int *tcp_socket = (int*)arg;    

    // 3、开始发送信息给服务器
    while (1)
    {
        char buf[1024] = {0};
        printf("请输入要发送给服务器的信息：\n");
        scanf("%s", buf);
        write(tcp_socket, buf, strlen(buf));

        if(strcmp(buf, "exit") == 0)
            break;
    }

    // 4、退出本线程
    pthread_exit(NULL); 

    // 5、关闭通信
    close(tcp_socket);

}