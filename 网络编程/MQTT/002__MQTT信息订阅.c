#include <stdio.h>
// 添加MQTT头文件
#include <mosquitto.h>

// 回调函数
void msg_callback(struct mosquitto *id, void *arg , const struct mosquitto_message *msg)
{
    printf("消息主题: %s\n", msg->topic);
    printf("消息QoS: %d\n", msg->qos);
    printf("消息长度: %d\n", msg->payloadlen);
    printf("收到消息: %s\n", (char *)msg->payload);

    return;
}


// 主函数
int main(void)
{
    // 1、初始化MQTT库
    mosquitto_lib_init();

    // 2、创建一个MQTT客户端对象(6级粉丝)
    struct mosquitto * client_fans = mosquitto_new("rose", true, NULL);

    // 3、链接到MQTT服务器(B站的服务器)
    int ret = mosquitto_connect(client_fans, "116.62.62.83", 1883, 60);
    if(ret != MOSQ_ERR_SUCCESS)
    {
        perror("mosquitto_connect fail !\n");
        return -1;
    }
    else
    {
        printf("mosquitto_connect success!\n");
    }

    // 4、订阅主题
    ret = mosquitto_subscribe(client_fans, NULL, "temp", 0);
    if(ret != MOSQ_ERR_SUCCESS)
    {
        perror("mosquitto_subscribe fail !\n");
        return -2;
    }
    else
    {
        printf("mosquitto_subscribe success!\n");
    }

    // 5、设置消息回调函数
    mosquitto_message_callback_set(client_fans, msg_callback);

    // 6、循环处理网络消息
    mosquitto_loop_forever(client_fans, -1, 1);

    return 0;
}