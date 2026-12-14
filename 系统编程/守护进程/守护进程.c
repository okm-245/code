#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
/**
  * @brief  守护进程前提设置
  * @note   断绝所有可能影响到该进程的情况(除了断电)
  * @param  None
  * @retval None
  */
void daemon_set(void)
{
    // 1，忽略挂断信号SIGHUP，防止被终端误杀
    signal(SIGHUP, SIG_IGN);

    // 2，退出父进程（原进程组组长），为能成功创建新会话做准备
    if(fork() > 0)
        exit(0);

    // 3，创建新会话，脱离原会话，脱离控制终端。
    setsid();

    // 4，断绝重新关联控制终端的可能性
    if(fork() > 0)
        exit(0);

    // 5，脱离原进程组，创建并进入只包含自身的进程组
    setpgid(0, 0);

    // 6，关闭父辈继承下来的所有文件
    for(int i=0; i<sysconf(_SC_OPEN_MAX); i++)
        close(i);

    // 7，避开系统文件权限掩码的干扰
    umask(0);

    // 8，避免所在路径被卸载
    chdir("/");

}

/**
  * @brief  记录当前时间(日志)
  * @note   None
  * @param  None
  * @retval None
  */
void log_time(const char * logfile)
{
    time_t current_time;					// 时间变量
    struct tm* local_time;					// 时间结构体
    char time_string[256];					// 时间存放字符串数组

    // 1、获取当前时间
    time(&current_time);                    // 获得时间参数		
    local_time = localtime(&current_time);	// 获取当前系统时间

    // 2、格式化时间(时间拼接函数)
    strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S %A\n", local_time);	

    // 3、将时间写入到日志文件中
    FILE *fp = fopen(logfile, "a");
    if(fp != NULL)
    {
        fprintf(fp, "%s\n", time_string);
        fclose(fp);
    }

}

// 主函数
int main(void)
{
    // 1、对该进程进行守护设置
    daemon_set();

    // 2、守护进程的要做的事情
    const char* log_file = "/tmp/1.txt";
    while(1)
    {
        log_time(log_file);
        sleep(5);
    }

}