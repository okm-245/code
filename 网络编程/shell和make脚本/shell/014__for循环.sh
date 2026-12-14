#!/bin/bash
#定义一个整型值
declare -i I=0;
for I in {1..100}
do
echo $I
done

#C语言的方式 
for ((i=1;i<=100;i++))
do 
echo $i 
done



