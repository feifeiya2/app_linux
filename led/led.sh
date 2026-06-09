#!/bin/bash

echo 131 > /sys/class/gpio/export
echo out > /sys/class/gpio/gpio131/direction
while true;
do
    echo 1 > /sys/class/gpio/gpio131/value
    sleep 1
    echo 0 > /sys/class/gpio/gpio131/value
    sleep 1
done
