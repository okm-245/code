#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/mman.h>   //mmap
#include <stdlib.h>
#include <string.h>
#include <linux/input.h>

char bmp_buf[800*480*3]={0};

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

int main(int argc,char **argv)
{
    struct input_event buf;



    //打开触摸屏设备
    int fd_ts=open("/dev/input/event0",O_RDONLY);

    if(fd_ts < 0)
    {
        perror("open /dev/input/event0");
        return -1;
    }


    //打开/dev/fb0
    int fd_lcd =open("/dev/fb0",O_RDWR);

    if(fd_lcd < 0)
    {
        printf("open /dev/fb0 fail\n");
        return -1;
    }

    char bmp_buf[2][800*480*3]={0};


    //将所有bmp的rgb数据存储到申请到的堆空间
    int i;
    int fd_bmp;

    const char *bmp_tbl[] = {
        "1.bmp","sp.bmp"       

    };
   

    for(i=0; i<2; i++)
    {
        fd_bmp=open(bmp_tbl[i],O_RDONLY);

        //定位到RGB数据的开头
        lseek(fd_bmp,54,SEEK_SET);

        //读取该bmp的所有RGB的数据
        read(fd_bmp,bmp_buf[i],800*480*3);

        //关闭bmp文件
        close(fd_bmp); 

    }


    //将设备文件/dev/fb0映射到内存
    unsigned int *pfb = mmap(NULL,          //映射区的起始地址由系统自动分配
                            800*480*4,      //映射内存的大小，往往填写文件的大小
                            PROT_READ|PROT_WRITE,//映射区的保护形式，当前是可读可写
                            MAP_SHARED,     //共享，把映射内存的数据同步到文件
                            fd_lcd,//映射的文件描述符
                            0);//文件的偏移量，0就不需要进行的偏移

    if(pfb == MAP_FAILED)
    {
        printf("mmap fail\n");
        return -1;
    }

    int ts_x=0,ts_y=0;
    int ts_x_old=0,ts_y_old=0;
    int x,y;    

    //显示背景图
    i=0;
    for(y=479; y>=0; y--)
    {
        for(x=0; x<800; x++,i+=3)
        {
            //对每个像素点进行赋值
            *(pfb+y*800+x)=(bmp_buf[0][i+2]<<16)|(bmp_buf[0][i+1]<<8)|bmp_buf[0][i];
        }
    }   



    while(1)
    {
        read(fd_ts,&buf,sizeof(buf));

        //绝对坐标值的事件
        if(buf.type == EV_ABS)
        {
            if(buf.code == ABS_X)
            {
                ts_x=buf.value * 800/1024;
                printf("ts_x=%d \n",ts_x);

            }

            if(buf.code == ABS_Y)
            {
                ts_y=buf.value * 480/600;
                printf("ts_y=%d \n",ts_y);
            }
        }    


        if(ts_y > ts_y_old)
        {
            if(ts_y>420)
                ts_y=479;

            for(y=ts_y,i=0; y>=0; y--)
            {
                for(x=0; x<800; x++,i+=3)
                {
                    //对每个像素点进行赋值
                    *(pfb+y*800+x)=(bmp_buf[0][i+2]<<16)|(bmp_buf[0][i+1]<<8)|bmp_buf[0][i];
                }
            } 

            ts_y_old=ts_y; 
            continue;
        }
        
        if(ts_y_old>ts_y)
        {
            if(ts_y<50)
                ts_y=0;

            for(y=479,i=0; y>=ts_y; y--)
            {
                for(x=0; x<800; x++,i+=3)
                {
                    //对每个像素点进行赋值
                    *(pfb+y*800+x)=(bmp_buf[1][i+2]<<16)|(bmp_buf[1][i+1]<<8)|bmp_buf[1][i];
                }
            } 

            ts_y_old=ts_y; 

            continue;
        }

              

       
    }


    //解除内存映射
    munmap(pfb,800*480*4);
   
    //关闭lcd设备文件
    close(fd_lcd);


    return 0;
}