#!/bin/bash

if [ "abc" = "123" ]
then
    echo "相等"
else
    echo "不相等"
fi

if [ "abc" = "123" ]; then
    echo "相等"
else
    echo "不相等"
fi