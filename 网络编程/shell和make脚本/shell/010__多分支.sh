#!/bin/bash

declare -i num=4

if [ $num -gt 10 ]
then
    echo "该数大于10"
elif [ $num -gt 5 ]
then
    echo "该数大于5"
else
    echo "该数小于5"   
fi