#include "my_mqtt.h"

struct mosquitto * client_fans;
/**
  * @brief  MQTT初始化
  * @note   None
  * @param  id：  客户端ID
  *         host：MQTT服务器所在IP地址
  * @retval 成功：返回0
  *         失败：返回非0
  */
int MY_MQTT_Init(const char *id, const char *host)
{
     // 1、初始化MQTT库
    mosquitto_lib_init();

    // 2、创建一个MQTT客户端对象(UP主)
    client_fans = mosquitto_new(id, true, NULL);

    // 3、链接到MQTT服务器(B站的服务器)
    int ret = mosquitto_connect(client_fans, host, 1883, 60);
    if(ret != MOSQ_ERR_SUCCESS)
    {
        perror("mosquitto_connect fail !\n");
        return -1;
    }

    // 4、成功链接，返回0
    printf("mosquitto_connect success!\n");
    return 0;

}



// 回调函数
void msg_callback(struct mosquitto *id, void *arg , const struct mosquitto_message *msg)
{
    printf("消息主题: %s\n", msg->topic);
    printf("消息QoS: %d\n", msg->qos);
    printf("消息长度: %d\n", msg->payloadlen);
    printf("收到消息: %s\n", (char *)msg->payload);

    return;
}


/**
  * @brief  MQTT订阅消息
  * @note   None
  * @param  sub:        // 需要订阅的主题 
  * @retval None
  */
void MY_MQTT_Subscribeb(const char *sub)
{
    // 4、订阅主题
    int ret = mosquitto_subscribe(client_fans, NULL, sub, 0);
    if(ret != MOSQ_ERR_SUCCESS)
    {
        perror("mosquitto_subscribe fail !\n");
        return;
    }
    else
    {
        printf("mosquitto_subscribe success!\n");
    }

    // 5、设置消息回调函数
    mosquitto_message_callback_set(client_fans, msg_callback);

    // 6、循环处理网络消息
    mosquitto_loop_forever(client_fans, -1, 1);

}


/**
  * @brief  MQTT释放资源
  * @note   None
  * @param  None
  * @retval None
  */
void MY_MQTT_UnInit(void)
{
    // 5、断开连接
    mosquitto_disconnect(client_fans);

    // 6、释放MQTT库
    mosquitto_lib_cleanup();
}