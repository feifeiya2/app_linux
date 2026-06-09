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

    if(mkfifo(FIFO_NAME, 0666) == -1) {
        perror("mkfifo error");
        exit(EXIT_FAILURE);
        return -1;
    }
    int fd = open(FIFO_NAME, O_WRONLY);
    if(fd == -1) {
        perror("open error");
        exit(EXIT_FAILURE);
        return -1;
    }

    printf("通道接通了，准备发送数据...\n");
    const char* msg = "Hello from the writer process!";
    write(fd, msg, strlen(msg) + 1);
    printf("数据发送完毕，关闭通道。\n");
    close(fd);
    return 0;
}