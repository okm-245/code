#!/bin/bash

# #普通变量
# VALUE="hello world"
# echo "普通变量:"$VALUE

# #环境变量，环境变量系统都要默认值
# echo "环境变量":$HOME
# echo "环境变量":$HOSTTYPE

#命令行变量
# echo $#     #命令行参数的个数
# echo $*     #命令行所有参数的值  
# echo $@     #命令行所有参数的值  
# echo $0     #表示获取第几个参数的值    $1 等价于 argv[0]  ,$2 等价于 argv[1] ... 
# echo $$     #获取当前脚本进程的pid
# echo $?     #获取命令(函数)的返回值,成功返回0，失败返回非0


declare -i NUM1=$1
declare -i NUM2=$2
declare -i SUM=$NUM1+$NUM2
# echo $#
# echo $1
# echo $2
# echo $
echo "SUM="$SUM