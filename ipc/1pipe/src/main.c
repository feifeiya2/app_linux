#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

int main() {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe error");
        exit(EXIT_FAILURE);
    }

    int pid = fork();
    if (pid == -1) {
        perror("fork error");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        close(fd[1]); //关闭写端
        printf("进入子进程，准备执行测试程序...\n");
        char* path = "../test/build/test"; 
        char pd_s[10];
        sprintf(pd_s, "%d", fd[0]);
        char* args[] = {path, pd_s, NULL};
        char* env[] = {NULL};
        if(execve(path, args, env) == -1) { //执行测试程序
            perror("execve");
            exit(EXIT_FAILURE);
        }
    } else {
        printf("进入父进程，准备发送数据...\n");
        close(fd[0]); //关闭读端
        sleep(3);
        char *message = "Hello, pipe!\n";
        write(fd[1], message, strlen(message) + 1); //写入数据到管道
    }

    return 0;
}