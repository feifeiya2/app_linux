#include <stdio.h>
#include <stdlib.h>

int main(){
    //使用标准库函数创建一个子进程

    system("ls -l"); //在子进程中执行ls -l命令
    return 0;
}
