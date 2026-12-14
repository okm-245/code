#!/bin/bash

declare -i NUM=1;
until [ $NUM -eq 101 ]  #判断NUM是否等于100
do
    echo $NUM
    NUM=$NUM+1
done