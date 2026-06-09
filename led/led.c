#include "led.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>

void led_init()
{
    int fd = open("/sys/class/gpio/gpio131/direction", O_RDWR);
    if(fd < 0) {
        perror("open");
        return;
    }
    if(write(fd, "out", 3) < 0) {
        perror("write");
        close(fd);
        return;
    }
    close(fd);
}

void led_on()
{
    int fd = open("/sys/class/gpio/gpio131/value", O_RDWR);
    if(fd < 0) {
        perror("open");
        return;
    }
    if(write(fd, "0", 1) < 0) {
        perror("write");
        close(fd);
        return;
    }
    close(fd);
}

void led_off()
{
    int fd = open("/sys/class/gpio/gpio131/value", O_RDWR);
    if(fd < 0) {
        perror("open");
        return;
    }
    if(write(fd, "1", 1) < 0) {
        perror("write");
        close(fd);
        return;
    }
    close(fd);
}

