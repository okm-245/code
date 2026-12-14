/**
  ******************************************************************************
  * @file    msg_process.h
  * @author  FZetc飞贼(方惠清) 
  * @version V1.0.2
  * @date    2024.9
  * @brief   数据信息处理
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
#ifndef __MSG_PROCESS_H        // 定义以防止递归包含
#define __MSG_PROCESS_H


// (1)、其它头文件
#include <stdio.h>
// stat函数
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
// opendir函数
#include <sys/types.h>
#include <dirent.h>
// 全局错误码声明所在的头文件
#include <errno.h>  
// strerror函数       
#include <string.h> 

// (2)、宏定义(函数、变量、常量)

// (3)、自定义类型(结构体、联合体、枚举)			

// (4)、函数声明
extern int MSG_PROCESS_GetIntDataBit(unsigned int num) ;
extern void MSG_PROCESS_GetGifPic(const char* dir_path, const char *gif_format, char gif_bmp_buf[200][50]);

// (5)、全局变量(声明)

// (6)、static全局变量(定义)

// (7)、static全局函数(实现)


#endif




