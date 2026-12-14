#!/bin/bash

# read VALUE  #从标准输入读取一行，并将其赋值给变量VALUE
# echo $VALUE #将变量VALUE的值输出到标准输出中

read -p "请输入一个数据:" NUM
echo -e "当前用户输入的数据为\n$NUM"
