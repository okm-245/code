#include "msg_process.h"

/** 
  * @brief  判断整型数是多少位
  * @note   None
  * @param  num： 非负整数
  * @retval 返回有多少位
  */
int MSG_PROCESS_GetIntDataBit(unsigned int num)          
{
    int count = 0;
    while (1)
    {
        num = num/10;
        count++;
        if(num == 0)
        {
            break;
        }
    }
    return count;
}


/** 
  * @brief  显示获取文件夹里面的动图的bmp图片
  * @note   None
  * @param  dir_path:   要显示gif动图所在的目录路径
  *         gif_format： gif动图的标准格式
  * @retval None
  */
void MSG_PROCESS_GetGifPic(const char* dir_path, const char *gif_format, char gif_bmp_buf[200][50])
{
    // 1、打开目录
    DIR* dp = opendir(dir_path);
    if(dp == NULL)
    {
        printf("PROBLEM: opendir %s error; REASON: %s; LINE: %d;\n", dir_path, strerror(errno), __LINE__);
        return;
    }

    // 2、读取目录文件信息，将里面的信息打印出来
    struct dirent *ds_msg_p = NULL;     // 定义目录属性结构体变量
    struct stat info;                   // 定义文件属性结构体变量
    char buf_path[128]   = {0};         // 拼接字符串(路径buf)
    char buf_format[128] = {0};         // 拼接字符串(gif格式buf)
    int  i               =  0;  
      

    while (1)
    {
        // A、读取目录项的信息
        ds_msg_p = readdir(dp);
        if(ds_msg_p == NULL)
            break;

        // B、判断不是"."和".."的信息
        if(strcmp(ds_msg_p->d_name, ".")!=0 && strcmp(ds_msg_p->d_name, "..")!=0)
        {
            
            // 清空相应的buf信息,并进行拼接
            bzero(buf_path, sizeof(buf_path));
            sprintf(buf_path, "%s/%s", dir_path, ds_msg_p->d_name);
            stat(buf_path, &info); 

            // 判断是普通文件的信息
            if(S_ISREG(info.st_mode))  
            {
                // 判断是bmp图片的信息
                char *p = ds_msg_p->d_name;
                p = p+strlen(ds_msg_p->d_name)-4;       // 移位到bmp路径名后面，再往后挪移4个位置，即可知道文件格式是什么
                if(strncmp(p,".bmp", 4) == 0 )
                {  
                    // 判断是gif动图格式的bmp图片
                    // a、拼接gif格式
                    sprintf(buf_format, "%s/%s%d.bmp", dir_path, gif_format, i);     // 百位

                    // b、判断bmp图片是否是想要的gif动图的bmp图片
                    if (strncmp(buf_path, buf_format, strlen(buf_format) - strlen(dir_path)-4) == 0)
                    {
                        // 将gif动图的bmp图片的路径名，赋值到二维数组中
                        strcpy(gif_bmp_buf[i], buf_format);
                        i++;

                        // 清空相应的buf信息,并进行拼接
                        bzero(buf_format, sizeof(buf_format));
                    }    
                }
            }

        }
    }

    // 3、关闭目录
    closedir(dp);
}

