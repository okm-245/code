#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>

#define MOVIE_PATH "/tmp/fifo"

static int fifo_fd;
static char movie_cmd_buf[256] = {0};
static char mp4_buf[256] = {0};

int movie_flag = 1;

// 0、打开管道文件，让命令得以从此管道输入 
int open_mplayer_fifo(void)
{
	//0.判断文件是否存在
	//存在   -->  0  --> 假  -->if的内容不执行
	//不存在 --> -1  --> 真  -->if的内容执行
	if(access(MOVIE_PATH,F_OK) == -1)  
	{
		//1.创建管道文件c
		int ret = mkfifo(MOVIE_PATH,0777);
		if(ret == -1)
		{
			printf("mkfifo error!\n");
			return 0;
		}	
	}

	//2.访问管道文件
	fifo_fd = open(MOVIE_PATH,O_RDWR);
	if(fifo_fd < 0)
	{
		printf("open fifo error!\n");
		return 0;
	}

	return 0;
}

// 1、关闭管道
void close_mplayer_fifo(void)
{
	close(fifo_fd);
}

// 2、播放视频
int start_movie(int movie_x, int movie_y, int movie_wide, int movie_high, char * movie_path)
{
	bzero(movie_cmd_buf, sizeof(movie_cmd_buf)); //清0
	sprintf(movie_cmd_buf, "mplayer -slave -quiet -input file=%s -geometry %d:%d -zoom -x %d -y %d %s &", 
		MOVIE_PATH, movie_x, movie_y, movie_wide, movie_high, movie_path);
	system(movie_cmd_buf);
	return 0;
}

// music: madpaly(控制)、音乐
// movie：mplayer、视频、管道(控制)

//3、视频音量
void adjust_movie_volume(int movie_volume_num)
{
	bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
	sprintf(movie_cmd_buf, "volume %d\n", movie_volume_num);	// -12到12
	write(fifo_fd,movie_cmd_buf,strlen(movie_cmd_buf));
}

//4、视频快进、快退
void movie_forward_behind(int movie_fw_bh_num)
{
	bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
	sprintf(movie_cmd_buf, "seek %d\n", movie_fw_bh_num);	  // 比如：负整数就是后退， 正整数快进
	write(fifo_fd,movie_cmd_buf,strlen(movie_cmd_buf));

}


//5、视频暂停/继续
void stop_movie(void)
{
	bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
	strcpy(movie_cmd_buf, "pause\n");
	write(fifo_fd,movie_cmd_buf,strlen(movie_cmd_buf));

}

//6、视频退出
int quit_movie()
{
	bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
	strcpy(movie_cmd_buf, "quit 0\n");
	write(fifo_fd,movie_cmd_buf,strlen(movie_cmd_buf));
	return 0;
}

//7、视频静音设置1为静音开启，0为关闭
void mute_movie(int mute_num)
{
	bzero(movie_cmd_buf, sizeof(movie_cmd_buf));
	sprintf(movie_cmd_buf, "mute %d\n", mute_num);
	write(fifo_fd,movie_cmd_buf,strlen(movie_cmd_buf));
}


// 主函数
int main(int argc, char const *argv[])
{
	// 1、打开视频控制管道文件
	open_mplayer_fifo();
	

	// 2、
	 while(1)
    {
        // a、填写要控制的命令
        printf("请输入要控制的命令:\n");
        printf("1、播放视频\n");
		printf("2、视频音量控制\n");
		printf("3、视频快进快退控制\n");
        printf("4、暂停/继续播放\n");
		printf("5、静音/放音\n");
        printf("6、退出视频\n");

        // b、执行命令
        int cmd = 0;
        char buf[1024] = {0};
		int a;

        scanf("%d", &cmd);
        while(getchar() != '\n');

        switch (cmd)
        {
            case 1:
                bzero(buf, sizeof(buf));
                printf("请输入要播放的视频:\n");
                scanf("%s", buf);
                while(getchar() != '\n');
                
                start_movie(0, 0, 800, 480, buf);
                break;

            case 2:
                printf("请输入音量:\n");
                scanf("%d", &a);
                while(getchar()!= '\n');
                adjust_movie_volume(a);
                break;
            case 3:
                printf("请输入快进/快退的数值:\n");
                scanf("%d", &a);
                while(getchar()!= '\n');
                movie_forward_behind(a);
                break;
            case 4:
			    //静音
                stop_movie();
                break;
            case 5:
                printf("请输入静音状态(1 为静音开启,0 为关闭）:\n");
                scanf("%d", &a);
                while(getchar()!= '\n');
                mute_movie(a);
                break;
            case 6:
                quit_movie();
                goto exit_system_label;
        }

    }
exit_system_label:
	// 3、打关闭视频控制管道文件
	close_mplayer_fifo();


	return 0;
}









