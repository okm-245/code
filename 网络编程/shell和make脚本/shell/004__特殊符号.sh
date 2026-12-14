#!/bin/bash

#双引号的作用
VALUE1="hello world"
echo $VALUE1

VALUE2="你好 $VALUE1"
echo $VALUE2

#单引号的作用
VALUE3='你好 $VALUE1'
echo $VALUE3

#反引号的作用
echo "this day is date"
echo "this day is `date`"
echo "this day is $(date +'%Y年%m月%d日')"