#include "my_mqtt.h"

struct mosquitto * client_up;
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
    client_up = mosquitto_new(id, true, NULL);

    // 3、链接到MQTT服务器(B站的服务器)
    int ret = mosquitto_connect(client_up, host, 1883, 60);
    if(ret != MOSQ_ERR_SUCCESS)
    {
        perror("mosquitto_connect fail !\n");
        return -1;
    }

    // 4、成功链接，返回0
    printf("mosquitto_connect success!\n");
    return 0;

}

/**
  * @brief  MQTT发布消息
  * @note   None
  * @param  topic:      // 发布消息的主题
  *         payload：   // 要发布的信息
  * @retval 成功：返回0
  *         失败：返回非0
  */
int MY_MQTT_Publish(const char *topic, const void *payload)
{
    // 4、发布消息(上传作品、更新动态等)
    int ret = mosquitto_publish(client_up, NULL, topic, strlen(payload), payload, 0, 0);
    if(ret != MOSQ_ERR_SUCCESS)
    {
        perror("mosquitto_publish fail !\n");
        return -1;
    }

    // 成功返回0
    printf("mosquitto_publish success!\n");
    return 0;
}


/**
  * @brief  MQTT释放资源
  * @note   None
  * @param  None
  * @retval None
  */
void MY_MQTT_UnInit(void)
{
    // 5、断开连接(up下线)
    mosquitto_disconnect(client_up);

    // 6、释放MQTT库
    mosquitto_lib_cleanup();
}