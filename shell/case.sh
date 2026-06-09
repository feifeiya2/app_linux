#!/bin/bash

mode=$1

case $mode in
    "start")
        echo "正在启动服务..."
        ;;
    "stop")
        echo "正在停止服务..."
        ;;
    "restart")
        echo "正在重启服务..."
        ;;
    *)
        echo "无效的操作: $mode"
        echo "用法: $0 {start|stop|restart}"
        ;;
esac