#!/bin/bash

#使用test
if test "$1" = "$2"
then
echo "字符串相等"
fi

#使用[]
if [ "$1" != "$2" ]
then
echo "字符串不相等"
fi

