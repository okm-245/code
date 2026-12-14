#include <stdio.h>      
#include <sys/types.h>  
#include <unistd.h>     
#include <stdlib.h>     
#include <sys/wait.h>
#include <errno.h>        
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int madplay_flag = 0;

// 1、播放音乐
void MADPLAY_Play(const char *music_path)  
{
    if (madplay_flag == 0)    // 只让其执行一次
    {
        char music_buf[50] = {0};
        sprintf(music_buf, "madplay  %s  & \n", music_path); 	// 在后台运行此命令
        system(music_buf);

        madplay_flag = 1;
    }
}

// 2、暂停音乐
void MADPLAY_Stop(void)
{
	system("killall -STOP  madplay &");
}

// 3、继续音乐
void MADPLAY_Continue(void)
{
	system("killall -CONT  madplay &");
}

// 4、退出音乐
void MADPLAY_Quit(void)
{
	system("killall -KILL  madplay &");
    madplay_flag = 0;
}

// 主函数
int main(int argc, char const *argv[])
{
    
    while(1)
    {
        // a、填写要控制的命令
        printf("请输入要发送的命令:\n");
        printf("1、播放音乐\n");
        printf("2、暂停播放\n");
        printf("3、继续播放\n");
        printf("4、退出音乐\n");

        // b、执行发送过来的命令
        int cmd = 0;
        char buf[1024] = {0};

        scanf("%d", &cmd);
        while(getchar() != '\n');

        switch (cmd)
        {
            case 1:
                if(madplay_flag == 0)
                {
                    bzero(buf, sizeof(buf));
                    printf("请输入要播放的音乐:\n");
                    scanf("%s", buf);
                    while(getchar() != '\n');
                    
                    MADPLAY_Play(buf);
                }
                else
                    printf("音乐正在播放中\n");

                break;

            case 2:
                MADPLAY_Stop();
                break;

            case 3:
                MADPLAY_Continue();
                break;

            case 4:
                MADPLAY_Quit();
                goto exit_system_label;
        }

    }
exit_system_label:

    return 0;
}
