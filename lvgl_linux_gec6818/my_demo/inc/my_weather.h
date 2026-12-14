#ifndef __MY_WEATHER_H        // 定义以防止递归包含
#define __MY_WEATHER_H 


#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include "lvgl.h"

extern void show_weather(char * city_addr, char * date_h, char * date_day);
extern void show_Future();
extern int my_weather(void);

// extern const lv_img_dsc_t duoyun;
// extern const lv_img_dsc_t dayu;
// extern const lv_img_dsc_t leizhengyu;
// extern const lv_img_dsc_t sun;
// extern const lv_img_dsc_t xiaoyu;
// extern const lv_img_dsc_t ying;
// extern const lv_img_dsc_t zhongyu;

// struct data
// {
//     char date[50];
//     char temperature[50];
//     char weather[50];
//     char manner[50];
//     char pm[50];
// };

// typedef struct {
//     const char *weather_description;
//     const void *image_declaration;
// } WeatherImagePair;

// WeatherImagePair weatherimg[] = 
// {
//     {"多云", &duoyun},
//     {"大雨", &dayu},
//     {"雷阵雨", &leizhengyu},
//     {"晴", &sun},
//     {"小雨", &xiaoyu},
//     {"阴",&ying},
//     {"中雨", &zhongyu},
    
// };

// LV_IMG_DECLARE(duoyun);
// LV_IMG_DECLARE(dayu);
// LV_IMG_DECLARE(leizhengyu);
// LV_IMG_DECLARE(duoyun);
// LV_IMG_DECLARE(sun);
// LV_IMG_DECLARE(ying);
// LV_IMG_DECLARE(zhongyu);

 
// // 定义未来6天的天气
// struct data day[6];


#endif