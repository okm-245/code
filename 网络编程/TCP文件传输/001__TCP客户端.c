#include <stdio.h>
#include <sys/types.h>         
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>

struct file_info
{
    char file_name[256];    // 文件的名字
    unsigned int file_size; // 文件的大小
};

// 发送信息线程函数
void* send_msg(void *arg)    
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());    

    // 2、接收来自创建线程函数的参数,并将其强转为原来的类型
    int *tcp_socket = (int*)arg;    

    // 3、发送信息
    while (1)
    {
        char buf[1024]  = {0};
        printf("请输入要发送给服务器端的信息：\n");
        scanf("%s", buf);
        write(*tcp_socket, buf, strlen(buf));

        if(strcmp(buf, "exit") == 0)
            break;
    }
    
    // 4、退出本线程
    pthread_exit(NULL); 
}


// 主函数
int main(int argc, char const *argv[])
{
    // 1、创建TCP客户端通信对象(a、拥有了一部手机)
    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);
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
    addr.sin_addr.s_addr = inet_addr("192.168.44.161");      // 设置IP地址为192.168.44.8 

    // 4、链接服务器(d、打电话给女朋友)
    if (connect(tcp_socket, (struct sockaddr *)&addr, sizeof(addr)) < 0) 
    {
        perror("连接服务器失败:\n");
        return -2;
    }
    else 
    {
        printf("连接服务器成功\n");

        // 创建接收信息的线程函数
        pthread_t recv_msg_tid;
        pthread_create(&recv_msg_tid, NULL, send_msg, (void*)&tcp_socket);
    }

    // 5、接收来自服务器端的文件(e、通话中)
    // A、获取服务器端打包来的信息
    struct file_info info;
    read(tcp_socket, &info, sizeof(info));
    printf("发过来的文件大小为：%d\n", info.file_size);
    printf("发过来的文件的名字为：%s\n", info.file_name);

    // B、接收服务器端发来的文件数据
    // a、拼接文件路径
    char file_dir[512] = {0};
    sprintf(file_dir, "./%s", info.file_name);

    // b、打开文件(创建、可写)
    FILE *fp = fopen(file_dir, "w+"); 

    // c、接收发过来的文件数据一直读取(发过来的数据)，一直写入(本地路径)
    while (1)
    {
        // 读取来自服务器端的数据
        char file_buf[1024] = {0};
        int ret = read(tcp_socket, file_buf, sizeof(file_buf));
        if (ret <= 0)
        {
            break;
        }
        
        // 将读取的数据，写入到本地文件
        fwrite(file_buf, ret, 1, fp);

    }

    // 6、关闭通信(f、挂断女朋友通话)
    close(tcp_socket);

}



// 1、设置结构体(文件信息结构体)
//     a、文件名字
//     b、文件的大小

// 2、接收文件的信息(结构体信息)
// 3、接收文件数据