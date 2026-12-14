#include "lcd.h"
#include "ts.h"
#include "font.h"
#include "buzzer.h"
#include "mplayer.h"
#include "msg_process.h"


int main(int argc, char const *argv[])
{
    // (1)、硬件资源初始化区域
    lcd_msg_p    lcd_p      =  LCD_Init(LCD_DEVPATH);
    ts_msg_p     ts_p       =  TS_Init(TS_DEVPATH);
    pic_msg_p    pic_p      =  PIC_Init(BMP_FORMAT);
    buzzer_msg_p buzzer_p   =  BUZZER_Init(BUZZER_DEVPATH);
 

    // (2)、功能具现化区域
    LCD_ShowColor(lcd_p, WHITE_COLOR, 800, 480, 0, 0);                         // 刷一个白色界面
    LCD_ShowPicture(lcd_p, pic_p,  "pic/1.bmp", 0, 0, 0);     // 刷音视频主界面
    

    while (1)
    {
        // 1、获取触摸屏的值
        TS_GetVal(ts_p);

        // 2、判断触摸屏的位置
        // a、音乐播放器
        if( ts_p->x>180&&ts_p->x<568  &&  ts_p->y>118&&ts_p->y<210 )
        {
            // 判断是否触摸了屏幕
            if (ts_p->touch == 0)
            {
                printf("我是音乐播放器\n");
                MPLAYER_Player(MUSIC);
            }
            else
            {
                BUZZER_Switch(buzzer_p, 1);
                usleep(50000);
                BUZZER_Switch(buzzer_p, 0);
                
            }
        }


        // b、视频播放器
        if( ts_p->x>180&&ts_p->x<568  &&  ts_p->y>258&&ts_p->y<400 )
        {
            // 判断是否触摸了屏幕
            if (ts_p->touch == 0)
            {
                printf("我是视频播放器\n");
                MPLAYER_Player(MOVIE);
            }
            else
            {
                BUZZER_Switch(buzzer_p, 1);
                usleep(50000);
                BUZZER_Switch(buzzer_p, 0);
            }
        }

    }
    
    // (3)、硬件资源回收区域
    LCD_UnInit(lcd_p);
    TS_UnInit(ts_p);
    PIC_UnInit(pic_p);
    BUZZER_UnInit(buzzer_p);
    MPLAYER_CloseFifo();

    return 0;
}
