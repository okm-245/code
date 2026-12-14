#include "mplayer.h"

static int  fifo_fd;
static int  mplayer_flag;
static int  fifo_flag;
static char mplayer_cmd[256];

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

void * ctrl_play(void *arg)
{
    // 1.创建一个通信管道
    mkfifo("/tmp/pipe", 0777);

    // 1.打开通信管道
    int fd = open("/tmp/pipe", O_RDWR);
    if (fd < 0)
    {
        perror("open");
    }

    // 2.向管道中写入数据
    while (1)
    {
        printf("1.快进 2.快退 3.暂停  4.继续  5.获取播放进度\n");
        int n = 0;
        scanf("%d", &n);
        /*

    seek <value> [type]
        定位电影的某些地方。
            0 是一个相对定位+/- <value>（默认值）。
            1 是定位<value>％在电影里。
            2 是寻求一个绝对位置的<value>秒。
        */
        if (n == 1)
        {
            printf("快进\n");

            write(fd, "seek +10 0\n", strlen("seek +10 0\n"));
        }
        else if (n == 2)
        {
            printf("快退\n");
            write(fd, "seek -10 0\n", strlen("seek -10 0\n"));
        }
        else if (n == 3)
        {
            printf("暂停\n");
            system("killall -STOP mplayer");
        }
        else if (n == 4)
        {
            printf("继续\n");
            system("killall -CONT mplayer");
        }
        else if (n == 5)
        {
            write(fd, "get_time_pos\n", strlen("get_time_pos\n"));
            /*
        get_time_length
            打印出当前文件的长度用秒表示。

        get_time_pos
            打印出在文件的当前位置用秒表示，采用浮点数。

        get_percent_pos
            打印出文件中的当前位置为整数百分比[0-100）。
            */
        }
    }
}

void *play(void *arg)
{
    // mplayer -slave -quiet -input  file=/home/gec/pipe  -geometry  0:0 -zoom -x 400 -y 400  mn.avi
    // file=/home/gec/pipe  管道通信控制文件
    //-geometry  0:0 播放的X坐标和Y坐标
    //-zoom -x 400 -y 400  播放的宽和高
    // 加载播放器进程
    FILE *fp = popen("mplayer -slave -quiet -input  file=/tmp/pipe  -geometry  0:0 -zoom -x 400 -y 400  ./movie/1.mp4", "r");
    if (fp == NULL)
    {
        perror("popen");
    }

    while (1)
    {
        // 读取播放的返回信息
        char buf[1024] = {0};
        char *p = fgets(buf, sizeof(buf), fp);
        if (p == NULL)
        {
            printf("播放结束\n");
            break;
        }
        printf("msg = %s", buf);
    }

    pclose(fp);
}

// 0、打开管道文件，让命令得以从此管道输入 
int MPLAYER_OpenFifo(void)
{
    if(fifo_flag == 0)
    {
        //0.判断文件是否存在
        //存在   -->  0  --> 假  -->if的内容不执行
        //不存在 --> -1  --> 真  -->if的内容执行
        if(access(MPLAYER_PATH,F_OK) == -1)  
        {
            //1.创建管道文件c
            int ret = mkfifo(MPLAYER_PATH,0777);
            if(ret == -1)
            {
                printf("mkfifo error!\n");
                return -1;
            }	
        }

        //2.访问管道文件
        fifo_fd = open(MPLAYER_PATH,O_RDWR);
        if(fifo_fd < 0)
        {
            printf("open fifo error!\n");
            return -2;
        }

        fifo_flag = 1;
    }

	return 0;
}

// 1、关闭管道
void MPLAYER_CloseFifo(void)
{
    fifo_flag = 0;
	close(fifo_fd);
}

// 2、播放音视频
void MPLAYER_Play(int x, int y, int w, int h, char * mplayer_path)
{
	if(mplayer_flag == 0)	// 只让其执行一次
	{
		bzero(mplayer_cmd, sizeof(mplayer_cmd)); //清0
		sprintf(mplayer_cmd, "mplayer -slave -quiet -input file=%s -geometry %d:%d -zoom -x %d -y %d %s &", 
			MPLAYER_PATH, x, y, w, h, mplayer_path);
		system(mplayer_cmd);
		mplayer_flag = 1;
	}
}

// 3、音视频音量
void MPLAYER_AdjustVolume(int movie_volume_num)
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	sprintf(mplayer_cmd, "volume %d\n", movie_volume_num);	// -12到12
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));
}

// 4、音视频快进、快退
void MPLAYER_ForwardBehind(int movie_fw_bh_num)
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	sprintf(mplayer_cmd, "seek %d\n", movie_fw_bh_num);	  // 比如：负整数就是后退， 正整数快进
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));
}


// 5、音视频暂停/继续
void MPLAYER_Stop(void)
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	strcpy(mplayer_cmd, "pause\n");
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));

}

// 6、音视频退出
void MPLAYER_Quit()
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	strcpy(mplayer_cmd, "quit 0\n");
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));
	mplayer_flag = 0;
}

// 7、视频静音设置1为静音开启，0为关闭
void MPLAYER_Mute(int mute_num)
{
	bzero(mplayer_cmd, sizeof(mplayer_cmd));
	sprintf(mplayer_cmd, "mute %d\n", mute_num);
	write(fifo_fd,mplayer_cmd,strlen(mplayer_cmd));
}

// 8、获取当前视频的长度
void MPLAYER_GetLength(void)
{
    // 方法一：使用mplayer -identify 1.mp4 > 1.txt      // 将视频的信息输出到1.txt中，再用文件IO获取里面的视频长度

    // 方法二：使用命令get_time_length写入，再重定向1.txt，再用文件IO获取里面的视频长度
    /*
        // 1、使用dup2函数进行重定向(原来是标准输出，现在定向到指定的文件中1.txt)
        // a、打开1.txt文件
        int fd = open("./1.txt", O_RDWR|O_CREAT|O_TRUNC);
        if (-1 == fd)
        {
            perror("open txt error!\n");
            return;
        }

        // b、将输出重定向到该文件中(1: 标准输出， fd：你要重定向的文件)
        dup2(fd, fileno(stdout));   // ？？？问题留存
        sleep(1);

        // 2、write会默认将输出内容，输出到输出设备中， 现在输出到文件1.txt中
        bzero(mplayer_cmd, sizeof(mplayer_cmd));
        sprintf(mplayer_cmd, "get_time_length\n");
        write(fifo_fd, mplayer_cmd, strlen(mplayer_cmd));
    */
}

/**
  * @brief  音视频播放器
  * @note   音乐播放、视频播放工鞥
  * @param  select: 1: 音乐播放器 2：视频播放器
  * @retval None
  */

 /*
void MPLAYER_Player(int select)
{
    // (1)、硬件资源初始化区域
    lcd_msg_p    lcd_p      =  LCD_Init(LCD_DEVPATH);
    ts_msg_p     ts_p       =  TS_Init(TS_DEVPATH);
    pic_msg_p    pic_p      =  PIC_Init(BMP_FORMAT);
    buzzer_msg_p buzzer_p   =  BUZZER_Init(BUZZER_DEVPATH);

    // (2)、功能具现化区域

    // 1、定义两个文件描述符
    int fd[2] = {0};
    int ret_p = pipe(fd);
    if (ret_p == -1)
    {
        printf("PROBLEM: create pipe error; REASON: %s; LINE: %d;\n", strerror(errno), __LINE__);
        return;
    }
    
    // 2，将管道设置为非阻塞
    long flag = fcntl(fd[0], F_GETFL);
    flag |= O_NONBLOCK;
    fcntl(fd[0], F_SETFL, flag);


    // 音乐播放器
    if (select == 1)
    {
        pid_t pid = fork();
        if (pid > 0)            // 父进程负责控制音乐播放器
        {
            // 刷音乐播放器的主界面
            LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/music.bmp", 0, 0, 0);     // 刷音视频主界面

            // 进入到这个音乐播放器的功能逻辑界面(要么用flag，要么使用while(1)死循环)
            while (1)
            {
                // 1、获取触摸屏的值
                TS_GetVal(ts_p);

                // 2、判断音乐功能
                // a、播放音乐
                if( ts_p->x>703&&ts_p->x<800  &&  ts_p->y>7&&ts_p->y<67 )
                {
                    // 判断是否触摸了屏幕
                    if (ts_p->touch == 0)
                    {
                        MPLAYER_OpenFifo();
                        MPLAYER_Play(0,0,0,0,"./music/4.mp3");
                        int cmd = 1;
                        write(fd[1], &cmd, sizeof(cmd));
                    }
                    else
                    {
                        // BUZZER_Switch(buzzer_p, 1);
                        LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/music_start.bmp", 640, 0, 0);
                        usleep(75000);
                        // BUZZER_Switch(buzzer_p, 0);
                        LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/music_menu.bmp", 640, 0, 0); 
                    }
                }

                // b、关闭音乐
                if( ts_p->x>703&&ts_p->x<800  &&  ts_p->y>102&&ts_p->y<161 )
                {
                    // 判断是否触摸了屏幕
                    if (ts_p->touch == 0)
                    {
                        MPLAYER_Quit();
                        int cmd = 2;
                        write(fd[1], &cmd, sizeof(cmd));
                    }
                    else
                    {
                        // BUZZER_Switch(buzzer_p, 1);
                        LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/music_end.bmp", 640, 0, 0);
                        usleep(75000);
                        // BUZZER_Switch(buzzer_p, 0);
                        LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/music_menu.bmp", 640, 0, 0);
                        
                    }
                }

                // c、退出音乐播放器
                if( ts_p->x>0&&ts_p->x<80  &&  ts_p->y>0&&ts_p->y<80 )
                {
                    // 判断是否触摸了屏幕
                    if (ts_p->touch == 0)
                    {
                        MPLAYER_Quit();
                        MPLAYER_CloseFifo();
                        int cmd = 3;
                        write(fd[1], &cmd, sizeof(cmd));
                        LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/main.bmp", 0, 0, 0);

                        int status;
                        waitpid(pid, &status, 0);        // 堵塞当前进程，等到子进程结束后，将其资源回收(pid是子进程id)
                        // wait(&status);                // 堵塞当前进程，直到其子进程结束后，将其资源回收
                        if (WIFEXITED(status))           // 判断是否是正常退出
                        {
                            printf("[%d]: 的子进程正常退出了，其退出值为：%d\n", getpid(), WEXITSTATUS(status));
                        }

                        break;
                    }
                    else
                    {
                        // BUZZER_Switch(buzzer_p, 1);
                        LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/music_ret.bmp", 0, 0, 0);
                        usleep(75000);
                        // BUZZER_Switch(buzzer_p, 0);
                        LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/music.bmp", 0, 0, 0);
                        
                    }
                }
            }
        }
        if(pid == 0)                // 子进程负责显示gif动图
        {
            char gif_buf[200][50] = {0}; 
            int cmd = 0;
            int i   = 0;
            MSG_PROCESS_GetGifPic("./zombie_bmp", "Frame", gif_buf);
            
            while (1)
            {
                read(fd[0], &cmd, sizeof(cmd));     // 需要将此处变为不堵塞
                if(cmd == 1)
                {
                    LCD_ShowPicture(lcd_p, pic_p,  gif_buf[i], 0, 240, 0);
                    i++;
                    if(i == 81)
                        i=0;
                    usleep(5000);
                }
                if (cmd == 3)
                {
                    exit(88);
                }
            }
        }   
    }
    // 视频播放器
    else if(select == 2)
    {
        // 刷视频播放器的主界面
        LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/movie.bmp", 0, 0, 0);     // 刷音视频主界面
        int mute_flag = 1;
        int volume    = 0;
        
        // 进入到这个视频播放器的功能逻辑界面(要么用flag，要么使用while(1)死循环)
        while (1)
        {
            // 1、获取触摸屏的值
            TS_GetVal(ts_p);

            // 2、判断视频功能
            // a、播放视频
            if( ts_p->x>703&&ts_p->x<800  &&  ts_p->y>0&&ts_p->y<94 )
            {
                // 判断是否触摸了屏幕
                if (ts_p->touch == 0)
                {
                    MPLAYER_OpenFifo();
                    MPLAYER_Play(124, 48, 554, 371,"./movie/1.mp4");
                }
                else
                {
                    // BUZZER_Switch(buzzer_p, 1);
                    usleep(75000);
                    // BUZZER_Switch(buzzer_p, 0); 
                }
            }

            // b、结束视频
            if( ts_p->x>703&&ts_p->x<800  &&  ts_p->y>112&&ts_p->y<183 )
            {
                // 判断是否触摸了屏幕
                if (ts_p->touch == 0)
                {
                    MPLAYER_Quit();
                }
                else
                {
                    // BUZZER_Switch(buzzer_p, 1);
                    usleep(75000);
                    // BUZZER_Switch(buzzer_p, 0); 
                }
            }

            // c、静音
            if( ts_p->x>0&&ts_p->x<96  &&  ts_p->y>194&&ts_p->y<264 )
            {
                // 判断是否触摸了屏幕
                if (ts_p->touch == 0)
                {
                    mute_flag = !mute_flag;
                    MPLAYER_Mute(mute_flag);
                    
                }
                else
                {
                    // BUZZER_Switch(buzzer_p, 1);
                    usleep(75000);
                    // BUZZER_Switch(buzzer_p, 0); 
                }
            }

            // d、声音加
            if( ts_p->x>0&&ts_p->x<96  &&  ts_p->y>108&&ts_p->y<180 )
            {
                // 判断是否触摸了屏幕
                if (ts_p->touch == 0)
                {
                    volume = volume + 5;
                    MPLAYER_AdjustVolume(volume);
                    printf("volume = %d\n", volume);
                    
                }
                else
                {
                    // BUZZER_Switch(buzzer_p, 1);
                    usleep(75000);
                    // BUZZER_Switch(buzzer_p, 0); 
                }
            }

            // e、声音加
            if( ts_p->x>0&&ts_p->x<96  &&  ts_p->y>272&&ts_p->y<351 )
            {
                // 判断是否触摸了屏幕
                if (ts_p->touch == 0)
                {
                    volume = volume - 5;
                    MPLAYER_AdjustVolume(volume);
                    printf("volume = %d\n", volume);
                    
                }
                else
                {
                    BUZZER_Switch(buzzer_p, 1);
                    usleep(75000);
                    BUZZER_Switch(buzzer_p, 0); 
                }
            }

            // f、退出视频播放器
            if( ts_p->x>0&&ts_p->x<80  &&  ts_p->y>0&&ts_p->y<80 )
            {
                // 判断是否触摸了屏幕
                if (ts_p->touch == 0)
                {
                    MPLAYER_Quit();
                    MPLAYER_CloseFifo();
                    usleep(200000);
                    LCD_ShowPicture(lcd_p, pic_p,  "./music_movie_bmp/main.bmp", 0, 0, 0);
                    break;
                }
                else
                {
                    // BUZZER_Switch(buzzer_p, 1);
                    usleep(75000);
                    // BUZZER_Switch(buzzer_p, 0); 
                }
            }

        }

    }
    

   // (3)、硬件资源回收区域
    LCD_UnInit(lcd_p);
    TS_UnInit(ts_p);
    PIC_UnInit(pic_p);
    BUZZER_UnInit(buzzer_p);
    MPLAYER_CloseFifo();
}
*/
