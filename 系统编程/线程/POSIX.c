#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

// 匿名信号量
sem_t music_s;
sem_t movie_s;

// 线程函数
void* MUSIC_ZomieJumpGif(void *arg __attribute__((unused)))    // 这个线程函数参数不使用的话，可以在此处添加
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());     

    // 2、正常运行的线程功能
    while (1)
    {
        sem_wait(&music_s);     // p操作
        printf("1、MUSIC_ZomieJumpGif\n");
    }
    
    // 线程退出
    pthread_exit(NULL);
}

void* MUSIC_ShowSingWord(void *arg __attribute__((unused)))    // 这个线程函数参数不使用的话，可以在此处添加
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());     

    // 2、正常运行的线程功能
    while (1)
    {
        sem_wait(&music_s);     // p操作
        printf("2、MUSIC_ShowSingWord\n");
    }
    
    // 线程退出
    pthread_exit(NULL);
}

void* MOVIE_Line(void *arg __attribute__((unused)))    // 这个线程函数参数不使用的话，可以在此处添加
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());     

    // 2、正常运行的线程功能
    while (1)
    {
        sem_wait(&movie_s);     // p操作
        printf("1、MOVIE_Line\n");
    }
    
    // 线程退出
    pthread_exit(NULL);
}

void* MOVIE_Ctrl(void *arg __attribute__((unused)))    // 这个线程函数参数不使用的话，可以在此处添加
{
    // 1、将自身设置为分离属性(此线程函数结束后，自动有人给它收尸)
    pthread_detach(pthread_self());     

    // 2、正常运行的线程功能
    while (1)
    {
        sem_wait(&movie_s);     // p操作
        printf("2、MOVIE_Ctrl\n");
    }
    
    // 线程退出
    pthread_exit(NULL);
}

// 主函数
int main(int argc, char const *argv[])
{
    // 1、初始化POSIX匿名信号量
    sem_init(&music_s, 0, 0);   // 音乐，一开始没有资源
    sem_init(&movie_s, 0, 0);   // 视频

    // 2、创建并运行子线程
    pthread_t MUSIC_ZomieJumpGif_tid;
    pthread_t MUSIC_ShowSingWord_tid;
    pthread_t MOVIE_Line_tid;
    pthread_t MOVIE_Ctrl_tid;

    pthread_create(&MUSIC_ZomieJumpGif_tid, NULL, MUSIC_ZomieJumpGif, NULL);
    pthread_create(&MUSIC_ShowSingWord_tid, NULL, MUSIC_ShowSingWord, NULL);
    pthread_create(&MOVIE_Line_tid, NULL, MOVIE_Line, NULL);
    pthread_create(&MOVIE_Ctrl_tid, NULL, MOVIE_Ctrl, NULL);


    // 3、主线程
    while (1)
    {
        printf("欢迎来到娱乐终端系统，请选择运动：\n");
        printf("1、音乐播放器\n");
        printf("2、视频播放器\n");

        int num = 0;
        scanf("%d", &num);
        while(getchar()!= '\n');

        switch (num)
        {
            case 1:
                sem_post(&music_s); // v操作
                break;

            case 2:
                sem_post(&movie_s); // v操作
                sem_post(&movie_s); // v操作
                break;
        }
    }
    


    return 0;
}
