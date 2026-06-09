#!/bin/bash

sorce=$1

if [ $sorce -ge 90 ]; then
    echo "成绩优秀"
elif [ $sorce -ge 80 ]; then
    echo "成绩良好"
elif [ $sorce -ge 60 ]; then
    echo "成绩及格"
else
    echo "成绩不及格"
fi