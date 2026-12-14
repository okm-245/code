#include <pthread.h>  
#include <stdio.h>  
#include <stdlib.h>  
#include <unistd.h>  

void* thread_function(void* arg) 
{  
    int oldstate;  

    // 禁用取消  
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE, &oldstate);  
  
    // 执行一些不能被取消的操作  
    // ...  
    while (1)
    {
        printf("我在执行一个很重要的事情，不能取消我\n");
        sleep(1);
    }
    
  
    // 恢复取消状态  
    pthread_setcancelstate(oldstate, NULL);  
  
    // 现在线程可以被取消了  
    // ...  
  
    return NULL;  
}  
  
int main() 
{  
    pthread_t thread;  
    pthread_create(&thread, NULL, thread_function, NULL);  
  
    // 假设在某个点，我们决定取消线程 (主线程)
    while (1)
    {
        printf("请输入要执行的动作\n");
        printf("1、正常运行\n");
        printf("2、取消线程\n");

        int num = 0;
        scanf("%d", &num);
        while(getchar()!= '\n');

        switch (num)
        {
            case 1:
                printf("正常运行中........\n");
                break;

            case 2:
                pthread_cancel(thread); 
                break;
        }
    }
    
    pthread_join(thread, NULL);  
    return 0;  
}