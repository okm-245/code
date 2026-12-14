#include "my_mqtt.h"

int main(void)
{
    // 1、初始化MQTT
    MY_MQTT_Init("rose", "127.0.0.1");

    // 2、订阅主题
    MY_MQTT_Subscribeb("zengjing");

    // 3、释放MQTT资源
    MY_MQTT_UnInit();
}