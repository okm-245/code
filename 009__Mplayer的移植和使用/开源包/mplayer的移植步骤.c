目录
一、mplayer的移植


==================一、mplayer的移植==================
(1)移植libmad
	1）在家目录新建libmad文件夹
		mkdir /home/gec/libmad
	2）解压libmad-0.15.1b.tar.gz到家目录
		tar xzvf libmad-0.15.1b.tar.gz -C ~
	3）进入libmad-0.15.1b
	4）配置libmad-0.15.1b，执行以下语句
		./configure --enable-fpm=arm --host=arm-linux --disable-shared --disable-debugging --prefix=/home/gec/libmad CC=arm-linux-gcc
		//假设出现错误：    修改Makefile 去掉129行 -fforce-mem 标志，因为arm-eabi编译器都不支持这个选项 。

   	5）在libmad-0.15.1b目录里，编译执行
		make 
		make install
		

(2)移植MPlayer
	1）解压MPlayer-1.0rc2.tar.bz2到家目录
		tar xjvf MPlayer-1.0rc2.tar.bz2 -C ~
	2）进入MPlayer-1.0rc2
	3）配置MPlayer-1.0rc2，执行以下语句	
		./configure --prefix=/home/gec/Mplayer  --cc=arm-none-linux-gnueabi-gcc --disable-gui  --target=arm-linux  --host-cc=gcc  --disable-freetype  --enable-fbdev  --disable-mencoder   --disable-sdl     --disable-live  --disable-dvdread  --disable-libdvdcss-internal --disable-x11 --enable-cross-compile  --disable-dvdnav --disable-dvdread-internal --disable-jpeg --disable-tga --disable-pnm   
		--disable-tv --disable-ivtv --disable-fontconfig --disable-xanim --disable-win32dll --disable-armv5te --disable-armv6 --enable-static
	4）在MPlayer-1.0rc2目录里，编译执行
		make
	5) 在MPlayer-1.0rc2目录里,找到生成的mplayer播放器
	
	6)将mplayer放到共享文件夹下，并再将它移植到开发板上即可
	
	
	
	
	