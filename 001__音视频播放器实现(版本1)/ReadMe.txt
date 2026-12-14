(1)、工程功能作用说明：
	1、使用C语言，实现自写图形库
		a、显示颜色块(任意位置、大小、长宽)


(2)、工程结构说明			
	├── Data		 相关资料(图片、音乐、视频、驱动等) 
	├── Executable	 生成的可执行文件
	├── Include		 头文件(声明)
	├── Library		 动静态库
	├── project.sh	 编译文件(脚本文件编译)
	├── Source		 源文件(定义、实现)
	└── Readme.txt	 说明书


(3)、工程使用说明
	1、将此工程放到linux系统中
	2、进入到该工程中，编译project.sh文件
		./project.sh  		// 编译
	3、编译生成的可执行文件main，会生成在Executable文件夹下，在开发板上执行此文件即可运行程序
		./Executable/main   // 执行程序