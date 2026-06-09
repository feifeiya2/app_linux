#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(){
    char buf[100];
    int fd = open("fork_test.txt", O_CREAT|O_RDWR, 0664);
    if (fd < 0)
    {
        perror("open error");
        return -1;
    }
    
    //使用fork函数创建一个子进程
    pid_t pid = fork();
    
    if(pid < 0){
        perror("fork error");
        return -1;
    }else if(pid == 0){
        //子进程执行的代码
        strcpy(buf, "This is the child process\n");
    }else{
        //父进程执行的代码
        strcpy(buf, "This is the parent process\n");
    }

    //将buf中的内容写入文件
    if(write(fd, buf, strlen(buf)) < 0){
        perror("write error");
        close(fd);
        exit(EXIT_FAILURE);
        return -1;
    }
    close(fd);
    //写入数据并关闭文件
    if(pid == 0){
        printf("子进程写入完毕\n");
    }else{
        printf("父进程写入完毕\n");
    }

    while(1);
    
    return 0;
}
