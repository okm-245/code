#!/bin/bash

#获取字符串的长度
# STR="hello world"
# echo "${#STR}" 

# #删除字符串：删除左边
# DIR="/home/gec/fhq_test/1.txt"
# echo "${DIR#/home/}"

# #删除字符串：删除右边
# echo "${DIR%1.txt}"

# #字符通配 
# TMP="123123123456456456"
# #echo "${TMP##*123}"    #从左往右删除123结尾的字符()
# echo "${TMP%%456*}"

STR="www.baidu.com"

DTR="${STR#www.}"
echo $DTR

TMP="${DTR%.com}"
echo "TMP=$TMP"
