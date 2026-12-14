/**
  ******************************************************************************
  * @file    mplayer.h
  * @author  FZetc飞贼(方惠清) 
  * @version V1.0.2
  * @date    2024.9
  * @brief   使用mplayer播放器实现音视频功能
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
#ifndef __MPLAYER_H        // 定义以防止递归包含
#define __MPLAYER_H


// (1)、其它头文件
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>


// (2)、宏定义(函数、变量、常量)
#define MPLAYER_PATH "/tmp/fifo"
#define MUSIC 1
#define MOVIE 2


// (3)、自定义类型(结构体、联合体、枚举)			

// (4)、函数声明
extern void *play(void *arg);
extern void * ctrl_play(void *arg);

extern int  MPLAYER_OpenFifo(void);
extern void MPLAYER_CloseFifo(void);
extern void MPLAYER_Play(int x, int y, int w, int h, char * mplayer_path);
extern void MPLAYER_AdjustVolume(int movie_volume_num);
extern void MPLAYER_ForwardBehind(int movie_fw_bh_num);
extern void MPLAYER_Stop(void);
extern void MPLAYER_Quit(void);
extern void MPLAYER_Mute(int mute_num);
extern void MPLAYER_Player(int select);
extern void MPLAYER_GetLength(void);

// (5)、全局变量(声明)

// (6)、static全局变量(定义)

// (7)、static全局函数(实现)


#endif




