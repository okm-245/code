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



// 接收信息线程函数
void* recv_msg(void *arg)    
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());    

    // 2、接收来自创建线程函数的参数,并将其强转为原来的类型
    int *new_socket = (int*)arg;    

    // 3、开始接收来自服务器的信息
    while (1)
    {
        // 接收信息
        char buf[1024]  = {0};
        read(*new_socket, buf, sizeof(buf));
        printf("从客户端接收到的信息为：%s\n", buf);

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
    printf("等待客户端的链接中!\n");
    int new_socket =  accept(tcp_socket, NULL, NULL);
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
        pthread_create(&send_msg_tid, NULL, recv_msg, (void*)&new_socket);
    }

    // 5、发送文件到客户端中(e、通话中)
    // A、打包文件的信息，并发到客户端中
    struct file_info info;

    // a、打开文件(以只读的权限)
    FILE *fp = fopen(argv[1], "r"); // ./1.txt  /home/gec/1.txt

    // b、获取文件的大小，并赋值
    fseek(fp, 0, SEEK_END);         // 让指针移动到文件末尾
    info.file_size = ftell(fp);     // 返回文件的大小
    rewind(fp);                     // 将文件指针移动到文件头处

    // c、获取文件的名字，并赋值(切割一下)    // /home/gec/1.txt
    int   c = '/';
    char *p = strrchr(argv[1], c);
    p = p+1;
    strcpy(info.file_name, p);
    printf("info.file_name = %s\n", info.file_name);

    // d、发送文件信息
    write(new_socket, &info, sizeof(info));

    // B、将文件数据发送出去(一直读取(本地文件的数据)，一直写入(发送数据))
    while (1)
    {
        // 读取文件的数据
        char file_buf[1024] = {0};
        int ret = fread(file_buf, 1, sizeof(file_buf), fp);
        if (ret <= 0)
        {
            break;
        }

        // 将文件数据发送出去
        write(new_socket, file_buf, ret);    

    }

    // 6、关闭通信(f、挂掉电话)
    close(tcp_socket);
    close(new_socket);

}
// 1、设置结构体(文件信息结构体)
//     a、文件名字
//     b、文件的大小

// 2、获取文件的信息，将结构体信息发送过去
// 3、再将文件数据发送出去