#include <unistd.h>                             // 一、linux系统自带的头文件
#include <stdio.h>
#include <stdlib.h>
#include "lvgl/lvgl.h"                          // 二、lvgl总功能(例程)的头文件
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"           // 三、输入输出设备头文件(显示屏、触摸屏)
#include "lv_drivers/indev/evdev.h"

#include "my_win.h"                             // 四、自己写的功能
#include "thread_pool.h"
#include "mplayer.h"
#include "tcp_client.h"
#include "my_image.h"
#include "cJSON.h"
#include "ui.h"
#include "my_font.h"
#include "my_weather.h"
#include "my_vm.h"


// 相关宏定义
#define DISP_BUF_SIZE (480 * 1024)
// 静态函数声明
static void hal_init(void);


// 主函数
int main(int argc, char const *argv[])
{
    // 一、初始化LVGL
    lv_init();

    // 二、初始化LVGL的HAL(显示器，输入设备，刻度)  // HAL：硬件抽象层
    hal_init();

    // 三、LVGL的例程应用(此处就是你调用你自己写的功能的地方)
    //==================================================================//
    my_vm();
    //my_weather();


    //==================================================================//

    // 四、定期调用lv_task处理程序，它也可以在定时器中断或操作系统任务中完成。
   
//    unsigned int time_count = 0;
// while (1) {
//     lv_timer_handler();
//     // 节拍累计
//     lv_tick_inc(5);
//     usleep(5 * 1000); 

//     /*屏幕无操作返回广告页面*/
//     if (lv_timer_get_idle() >= 100) {
//         time_count++;
//         printf("time_count = %d\n", time_count);
//     } else {
//         time_count = 0;
//     }
//     if (time_count >= 3000) {
//         Advertisement(); // 跳转广告页面
//     }
// }
while (1)
{
    lv_timer_handler();
    // 节拍累计
    lv_tick_inc(5);
    usleep(5 * 1000);
}

}

/**
 * Initialize the Hardware Abstraction Layer (HAL) for the LVGL graphics
 * library
 */
static void hal_init(void)
{
    // 输出设备初始化及注册
    fbdev_init();
    /*A small buffer for LittlevGL to draw the screen's content*/
    static lv_color_t buf[DISP_BUF_SIZE];
    /*Initialize a descriptor for the buffer*/
    static lv_disp_draw_buf_t disp_buf;
    lv_disp_draw_buf_init(&disp_buf, buf, NULL, DISP_BUF_SIZE);
    /*Initialize and register a display driver*/
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf   = &disp_buf;
    disp_drv.flush_cb   = fbdev_flush;
    disp_drv.hor_res    = 800;
    disp_drv.ver_res    = 480;
    lv_disp_drv_register(&disp_drv);

    // 输入设备初始化及注册
    evdev_init();
    static lv_indev_drv_t indev_drv_1;
    lv_indev_drv_init(&indev_drv_1); /*Basic initialization*/
    indev_drv_1.type = LV_INDEV_TYPE_POINTER;
    /*This function will be called periodically (by the library) to get the mouse position and state*/
    indev_drv_1.read_cb = evdev_read;
    lv_indev_drv_register(&indev_drv_1);  // lv_indev_t *mouse_indev = lv_indev_drv_register(&indev_drv_1);
}


