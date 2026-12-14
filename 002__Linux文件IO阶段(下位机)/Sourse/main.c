#include "lcd.h"
#include "ts.h"
#include "font.h"
#include "buzzer.h"

int main(int argc, char const *argv[])
{
    // (1)、硬件资源初始化区域
    lcd_msg_p    lcd_p      =  LCD_Init(LCD_DEVPATH);
    ts_msg_p     ts_p       =  TS_Init(TS_DEVPATH);
    pic_msg_p    pic_p      =  PIC_Init(BMP_FORMAT);
    buzzer_msg_p buzzer_p   =  BUZZER_Init(BUZZER_DEVPATH);

    // (2)、功能具现化区域
    LCD_ShowColor(lcd_p, WHITE_COLOR, 800, 480, 0, 0);
    LCD_ShowPicture(lcd_p, pic_p,  "./kunkun1.bmp", 200, 100, 12);
    //LCD_ShowColorFont(lcd_p, 56, 800, 100, getColor( 0,255,255,255), 80, 0, "欢迎光临！",getColor( 0,0,0,0), 0, 0, 20);
    //LCD_ShowPicFont(lcd_p, 56, "./kunkun2.bmp" , 0, 200, "坤坤我爱你！！！你真帅！！",getColor( 0,0,255,0), 0, 0, 0);
    
    while (1)
    {
        // 1、获取触摸屏的值
        TS_GetVal(ts_p);

        // 2、判断触摸屏的位置
        if( ts_p->x>100&&ts_p->x<300  &&  ts_p->y>100&&ts_p->y<300 )
        {
            // 判断是否触摸了屏幕
            if (ts_p->touch == 0)
            {
                LCD_ShowColor(lcd_p, GREEN_COLOR, 200, 200, 100, 100);
            }
            else
            {
                BUZZER_Switch(buzzer_p, 1);
                LCD_ShowColor(lcd_p, RED_COLOR, 200, 200, 100, 100);
                usleep(50000);
                BUZZER_Switch(buzzer_p, 0);
            }
        }

        // 3、判断触摸屏的滑动方向
        if (ts_p->left_flag == 1)
        {
           printf("左划\n");
           ts_p->left_flag = 0;
        }

        if (ts_p->right_flag == 1)
        {
           printf("右划\n");
           ts_p->right_flag = 0;
        }
        
    }
    
    // (3)、硬件资源回收区域
    LCD_UnInit(lcd_p);
    TS_UnInit(ts_p);
    PIC_UnInit(pic_p);
    BUZZER_UnInit(buzzer_p);

    return 0;
}
