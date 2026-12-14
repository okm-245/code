/**
  ******************************************************************************
  * @file    my_config.h
  * @author  FZetc飞贼(方惠清) 
  * @version V1.0.2
  * @date    2024.8
  * @brief   系统配置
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
#ifndef __MY_CONFIG_H        // 定义以防止递归包含
#define __MY_CONFIG_H

// (1)、其它头文件

// (2)、宏定义(函数、变量、常量)

// (3)、自定义类型(结构体、联合体、枚举)			
/* 精确宽度有符号整数类型 */
typedef   signed           char int8_t;
typedef   signed short     int  int16_t;
typedef   signed           int  int32_t;

typedef int32_t s32;
typedef int16_t s16;
typedef int8_t  s8;

/* 精确宽度无符号整数类型 */
typedef unsigned           char uint8_t;
typedef unsigned short     int  uint16_t;
typedef unsigned           int  uint32_t;

typedef uint32_t  u32;
typedef uint16_t u16;
typedef uint8_t  u8;

// (4)、函数声明

// (5)、全局变量(声明)

// (6)、static全局变量(定义)

// (7)、static全局函数(实现)


#endif




