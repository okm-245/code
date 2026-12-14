//服务端
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

struct all_info
{
    char type;          //消息类型
    char cname[64];     //商品中文名
    int number;         //购买的商品数量
    float price;        //总价格
    char payment[64];   //支付方式
};

struct link_node
{
    char jpgpath[128];                  //存放图片路径名
    char cname[64];                     //中文商品名
    char name[32];                      //英文商品名
    float price;                        //商品价格
    int number;                         //商品数量
};



void *send_data(void *arg)
{
    
    int sockfd = *((int*)arg);
    int cmd, ret;
    char send_buff[1024]={0};
    struct link_node *new_node;
    new_node = malloc(sizeof(struct link_node));

    while(1)
    {
        printf("输入1进行添加新商品\n");
        scanf("%d", &cmd);
        memset(send_buff, 0, sizeof(send_buff));
        switch(cmd)
        {
        case 1:
            printf("请输入商品图片路径:\n");
            scanf("%s", new_node->jpgpath);
            printf("请输入中文名称:\n");
            scanf("%s", new_node->cname);
            printf("请输入英文名称:\n");
            scanf("%s", new_node->name);
            printf("请输入价格:\n");
            scanf("%f", &new_node->price);
            printf("请输入数量:\n");
            scanf("%d", &new_node->number);

            sprintf(send_buff, "%s %s %s %f %d\n", new_node->jpgpath, new_node->cname, new_node->name, new_node->price, new_node->number);

            ret = send(sockfd, send_buff, sizeof(send_buff), 0);
            break;
        
        default:
            break;
        }
        printf("\n");
        while (getchar() != '\n');
    }
    
}


int main(void)
{
    time_t time;
    int sockfd;
    int ret;
    char recv_buff[256] = {0}; 

    //获取时间结构体
    struct timeval tv;
    struct tm* ptm;
    char time_string[40];

    //定义获取全部信息结构体
    struct all_info *goods_info;
    goods_info = malloc(sizeof(struct all_info));

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == -1)
    {
        printf("sockfd fail\n");
        return -1;
    }

    //所以设置端口号可以复用,这两条语句放在 绑定bind 之前
    int optval = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR,&optval, sizeof(optval));

    //服务端信息设置
    struct sockaddr_in serverAddr;//服务端
    serverAddr.sin_family = AF_INET;//地址族 IPV4协议
    serverAddr.sin_port = htons(8888);//主机端口号转成网络端口号
    serverAddr.sin_addr.s_addr =inet_addr("192.168.44.161");//主机ip转换为网络ip

    ret = bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(struct sockaddr_in));//绑定自己的ip与端口
    if(ret == -1)
    {
        printf("bind fail\n");
        return -1;
    }
    ret = listen(sockfd, 5);//监听,设置最多连接的客户端总数
    if(ret == -1)
    {
        printf("listen fail\n");
        return -1;
    }

    //客户端信息设置
    struct sockaddr_in clientAddr;//客户端

    int len = sizeof(struct sockaddr_in);

    int newCentfd = accept(sockfd, (struct sockaddr *)&clientAddr, &len);//等待客户端连接
    if(newCentfd == -1)
    {
        printf("accept fail\n");
        return -1;
    }
    
    //设置线程
    pthread_t thread;
    //设置线程分离属性
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    //创建线程,接受数据
    pthread_create(&thread, &attr, send_data, &newCentfd);

    //打印客户端ip与端口号
    printf("客户端ip:%s,端口号:%d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));

    while(1)
    {
        //接收客户端的数据
        printf("等待设备注册\n");
        ret = recv(newCentfd, recv_buff, sizeof(recv_buff), 0);
        if(ret == -1)
        {
            printf("recv fail\n");
            return -1;
        }
        if(ret == 0)
        {
            printf("客户端已经断开\n");
            break;
        }

          printf("新设备链接等待注册设备名.....\n");

        //读取一个字节，实际读取的是消息类型
        strncpy(&goods_info->type, recv_buff, 1);
        

        //如何消息类型为1时，为购买信息，将购买信息存到文件中
        if(strcmp(&goods_info->type, "1") == 0)
        {
            //将接收的数据进行拆分
            sscanf(recv_buff, "%c %s %d %f %s", &goods_info->type, goods_info->cname, &goods_info->number, &goods_info->price, goods_info->payment);
            
            memset(recv_buff, 0, sizeof(recv_buff));

            sprintf(recv_buff, "购买%s,总数%d,总金额%.1f元,%s", goods_info->cname, goods_info->number, goods_info->price, goods_info->payment);
            

            //获取时间
            gettimeofday(&tv, NULL);
            ptm = localtime (&(tv.tv_sec));
            strftime (time_string, sizeof(time_string), "%Y-%m-%d", ptm);//输出格式为: 2003-03-03

            //将购买信息存到文件中
            FILE *fp;
            fp = fopen("payment.txt", "a");
            if(fp == NULL)
            {
                perror("open fail");
                return -1;
            }
            fprintf(fp, "%s %s\n", time_string, recv_buff);
            fclose(fp);
            memset(goods_info, 0, sizeof(struct all_info));
            memset(time_string, 0, sizeof(time_string));
        }

        //如何消息类型为2时，为商品缺货信息
        if(strcmp(&goods_info->type, "2") == 0)
        {   
            sscanf(recv_buff, "%c %s", &goods_info->type, goods_info->cname);
            memset(recv_buff, 0, sizeof(recv_buff));
            sprintf(recv_buff, "%s已售完,请进行补货", goods_info->cname);
            printf("sell:%s\n", recv_buff);
            memset(goods_info, 0, sizeof(struct all_info));
        }

        usleep(100);
        memset(recv_buff, 0, sizeof(recv_buff));
    }

    close(newCentfd);
    close(sockfd);
    return 0;
}
