/**
  ******************************************************************************
  * @file    tcp_client.h
  * @author  FZetc飞贼(方惠清)
  * @version V1.0.2
  * @date    2024.9
  * @brief   tcp客户端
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
#ifndef __TCP_CLIENT_H        // 定义以防止递归包含
#define __TCP_CLIENT_H

// (1)、其它头文件
#include <stdio.h>
#include <sys/types.h>         
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>

// (2)、宏定义(函数、变量、常量)

// (3)、自定义类型(结构体、联合体、枚举)	

// (4)、函数声明
extern void* TCP_CLIENT_Init(void);
extern void* TCP_CLIENT_RecvMsg(void *arg);
extern void* TCP_CLIENT_SendMsg(void *arg);

// (5)、全局变量(声明)

// (6)、static全局变量(定义)

// (7)、static全局函数(实现)


#endif




