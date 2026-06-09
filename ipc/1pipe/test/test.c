#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

int main(int argc, char *argv[]) {
    char buffer[100];
    printf("子进程 (PID: %d)：等待父进程发送数据...\n", getpid());
    int read_len = read(atoi(argv[1]), buffer, sizeof(buffer));
    printf("收到数据：%s\n", buffer);
    return 0;
}
