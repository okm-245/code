#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// 线程的ID设置
static pthread_t play_game_ptid;
static pthread_t watch_tv_ptid;
static pthread_t listen_to_music_ptid;

// 玩游戏
void* play_game(void* arg)
{
    int count = 0;
    while (1)
    {
        printf("play_game.........\n");
        count++;
        if (count == 5)
        {
            printf("play_game: exit!\n");
            pthread_cancel(listen_to_music_ptid);   // 在临死之前，拖听音乐一起殉情
            break;
        }
        
        sleep(1);
    }

    // 线程的退出的作用
    // 1、可以让系统更快的知道线程函数退出了，可以更快地给其收尸
    // 2、可以让这个线程写上临终遗言
    pthread_exit(NULL);

    // 线程的结合
    // pthread_join(play_game_ptid, NULL);  // 可以写在此处，方便退出后，立马回收资源，也可以在其它线程回收
}

// 看视频
void*  watch_tv(void* arg)
{
    int count = 0;
    while (1)
    {
        printf(".........watch_tv.........\n");
        count++;
        if (count == 10)
        {
            printf("watch_tv: exit!\n");
            break;
        }
        sleep(1);
    
    }
    // 线程的退出
    pthread_exit(NULL);
}


// 听音乐
void* listen_to_music(void* arg)
{
    int count = 0;
    while (1)
    {
        printf(".........listen_to_music\n");
        count++;
        if (count == 15)
        {
            printf("listen_to_music: exit!\n");
            break;
        }
        sleep(1);
    }
    // 线程的退出
    pthread_exit(NULL); 
}



int main(int argc, char const *argv[])
{   



    // 1、线程的创建
    pthread_create(&play_game_ptid, NULL, play_game, NULL);
    pthread_create(&watch_tv_ptid, NULL, watch_tv, NULL);
    pthread_create(&listen_to_music_ptid, NULL, listen_to_music, NULL);
        

    // 2、线程的结合(回收资源)
    pthread_join(play_game_ptid, NULL);         // 如果相应子线程函数没有死，那么此处将形成堵塞
    printf("已经给play_game线程收尸了\n");
    pthread_join(watch_tv_ptid, NULL);         
    printf("已经给watch_tv线程收尸了\n");
    pthread_join(listen_to_music_ptid, NULL);         
    printf("已经给listen_to_music线程收尸了\n");

    return 0;
}
