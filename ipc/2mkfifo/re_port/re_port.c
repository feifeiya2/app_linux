#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FIFO_NAME "/tmp/myfifo"

int main() {
    int fd = open(FIFO_NAME, O_RDONLY);
    if(fd == -1) {
        perror("open error");
        exit(EXIT_FAILURE);
        return -1;
    }
    sleep(3); // 确保写端已经准备好

    printf("通道接通了，准备接收数据...\n");
    char msg[100];
    read(fd, msg, sizeof(msg));
    printf("收到的数据是：%s\n", msg);
    printf("数据接收完毕，关闭通道。\n");
    close(fd);
    return 0;
}