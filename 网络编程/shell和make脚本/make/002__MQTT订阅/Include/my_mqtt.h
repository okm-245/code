/**
  ******************************************************************************
  * @file    my_mqtt.h
  * @author  FZetc飞贼(方惠清) 
  * @version V1.1.2
  * @date    2024.9
  * @brief   mqtt协议订阅功能
  *          
  ******************************************************************************
  * @attention
  *  注意：
  *     本文档只供学习使用，不得商用，违者必究
  *	 推广：
  *  	合作交流建议：FZetcSnitch@163.com
  *		网站建设推广：www.FZetc.com
  *  	微信公众号：  FZetc飞贼 
  *
  ******************************************************************************
  */
#ifndef __MY_MQTT_H        // 定义以防止递归包含
#define __MY_MQTT_H

// (1)、其它头文件
#include <stdio.h>
#include <mosquitto.h>
#include <string.h>

// (2)、宏定义(函数、变量、常量)

// (3)、自定义类型(结构体、联合体、枚举)			

// (4)、函数声明
extern int  MY_MQTT_Init(const char *id, const char *host);
extern void msg_callback(struct mosquitto *id, void *arg , const struct mosquitto_message *msg);
extern void MY_MQTT_Subscribeb(const char *sub);
extern void MY_MQTT_UnInit(void);

// (5)、全局变量(声明)

// (6)、static全局变量(定义)

// (7)、static全局函数(实现)


#endif




