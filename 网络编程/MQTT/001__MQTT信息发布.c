#include <stdio.h>

// 添加MQTT头文件
#include <mosquitto.h>

int main(void)
{
    // 1、初始化MQTT库
    mosquitto_lib_init();

    // 2、创建一个MQTT客户端对象(UP主)
    struct mosquitto * client_up = mosquitto_new("jack", true, NULL);

    // 3、链接到MQTT服务器(B站的服务器)
    int ret = mosquitto_connect(client_up, "127.0.0.1", 1883, 60);
    if(ret != MOSQ_ERR_SUCCESS)
    {
        perror("mosquitto_connect fail !\n");
        return -1;
    }
    else
    {
        printf("mosquitto_connect success!\n");
    }
    
    // 4、发布消息(上传作品、更新动态等)
    ret = mosquitto_publish(client_up, NULL, "temp", 5, "hello", 0, 0);
    if(ret != MOSQ_ERR_SUCCESS)
    {
        perror("mosquitto_publish fail !\n");
        return -2;
    }
    else
    {
        printf("mosquitto_publish success!\n");
    }

    // 5、断开连接(up下线)
    mosquitto_disconnect(client_up);

    // 6、释放MQTT库
    mosquitto_lib_cleanup();

}

// 1、真的没有这个函数
// 2、你没有一起编译这个.c源文件
// 3、你没有一起编译库文件(封装了的源文件)
// 4、你没有指定这个库文件的路径，系统找不到
