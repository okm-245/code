#!/bin/bash
#定义一个数组 
# declare -a season=('Spring' 'Summer' 'Autumn' 'Winter')
# #输出数组中的第一个元素 
# echo ${season[0]} 

# #season[*] 数组所有元素
# for str in ${season[*]}
# do 
# echo $str
# done
cle
# for str  in `ls`  #把ls获取的的字符串不断赋值给  str 
# do 
# echo $str
# done

for str  in `find /mnt -name  *.jpg `  #把ls获取的的字符串不断赋值给  str 
do 
echo $str
done
