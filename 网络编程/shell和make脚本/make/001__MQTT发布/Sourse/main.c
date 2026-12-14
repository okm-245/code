#include "my_mqtt.h"

int main(void)
{
    // 1、初始化MQTT
    MY_MQTT_Init("jack", "127.0.0.1");

    // 2、发布主题
    MY_MQTT_Publish("zengjing", "每呼吸1秒钟,就会损失1秒钟的寿命");

    // 3、释放MQTT资源
    MY_MQTT_UnInit();
}