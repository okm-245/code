CC     =gcc
ELF    =./Executable/main
SRC    =$(wildcard ./Source/*.c)
CFLAGS =-I./Include -L./Library -lpthread
OBJ    =$(patsubst %.c, %.o, $(SRC))

%.o:%.c
	$(CC) $< -o $@ -c $(CFLAGS)

$(ELF):$(OBJ)
	$(CC) $^ -o $@ $(CFLAGS)

clean:
	$(RM) $(ELF) $(OBJ)

send:
	cp Data/ /home/gec/nfs_shared/ -rf

main:
	./Executable/main

# CC     = gcc 									#编译器版本
# ELF    = ./Executable/main					#设置生成可执行文件的位置
# SRC    = $(wildcard ./Source*.c)				#获取当前Source文件夹下所有.c文件
# CFLAGS =  -I./Include -L./Library -lpthread	#编译标志(指定头文件路径(-I./inc)、指定库文件路径(-L./lib)、链接库(-lpthread)、优化等级(-O3)、是否生成GDB调试信息(-g0))
# OBJ    = $(patsubst %.c, %.o, $(SRC))			#将Source文件夹下所有.c文件，替换成.o文件(没有实际生成)

# %.o:%.c										#根据.c文件来实际生成.o文件
# 	$(CC) $< -o $@ -c $(CFLAGS)					#$<:代表其所在规则的依赖列表的第一个文件的完整名称, $@:代表其所在规则的目标的完整名称 -o:生成 -c编译中间文件(.o文件) 

# $(ELF):$(OBJ)									#$^:代表其所在规则的依赖列表
# 	$(CC) $^ -o $@ $(CFLAGS)

# clean:										#删除.o中间(链接)文件、可执行文件
# 	$(RM) $(ELF) $(OBJ)

# send:
# 	cp Data/ /home/gec/nfs_shared/ -rf