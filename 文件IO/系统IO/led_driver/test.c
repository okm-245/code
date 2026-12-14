#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define CMD_LED_ON		_IOW('L',0,unsigned long)
#define CMD_LED_OFF		_IOW('L',1,unsigned long)

#define CMD_LED_ALL_ON	_IO('L',2)
#define CMD_LED_ALL_OFF	_IO('L',3)

int main(int argc,char **argv)
{

	int i;
	int fd_led = open("/dev/myled",O_RDWR);
	
	if(fd_led < 0)
	{
		perror("open /dev/myled");
		
		return -1;
		
	}
	
	while(1)
	{   //跑马灯
		for(i=7; i<=10; i++)
		{
			
			ioctl(fd_led,CMD_LED_ON,i);
			
			sleep(1);	

			ioctl(fd_led,CMD_LED_OFF,i);
			
			sleep(1);				
			
		}
	//流水灯
		
			
			ioctl(fd_led,CMD_LED_ON,7);
			sleep(1);

			ioctl(fd_led,CMD_LED_ON,8);
			sleep(1);

			ioctl(fd_led,CMD_LED_ON,9);
			sleep(1);

			ioctl(fd_led,CMD_LED_ON,10);
			sleep(1);	

			ioctl(fd_led,CMD_LED_ALL_OFF);
			sleep(1);				
			
		
	}

	close(fd_led);

	return 0;
	
}
