#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <linux/input.h>

int main(int argc, char *argv[])
{
    int fd = open("/dev/input/event1", O_RDONLY);
    if (fd < 0)
    {
        perror("Failed to open input device");
        return 1;
    }

    struct input_event ev;
    int x,y;
    while(1){
        read(fd, &ev, sizeof(ev)); // 读取事件
        if(ev.type == EV_ABS) // 处理绝对坐标事件
        {
            if(ev.code == 53)
                x = ev.value;
            else if(ev.code == 54)
                y = ev.value;
            printf("Touch at (%d, %d)\n", x, y);
        }
    }
    return 0;
}
