#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <linux/input.h>

int main(int argc, char *argv[])
{
    int fd = open("/dev/input/event1", O_NONBLOCK);
    if (fd < 0)
    {
        perror("Failed to open input device");
        return 1;
    }

    struct input_event ev;
    int x,y;
    while(1){
        if(read(fd, &ev, sizeof(ev)) > 0) // 读取事件，实际应用中应处理事件数据
        {
            if(ev.type == EV_ABS) // 处理绝对坐标事件
            {
                if(ev.code == 53)
                    x = ev.value;
                else if(ev.code == 54)
                    y = ev.value;
                printf("Touch at (%d, %d)\n", x, y);
            }
        }else{
            printf("No event\n");
            usleep(100000); // 休眠100ms，避免CPU占用过高
        }
        
    }
    return 0;
}
