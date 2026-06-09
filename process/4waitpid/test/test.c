#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char *argv[]){
    printf("child process is running, pid = %d\n", getpid());
    printf("ppid = %d\n", getppid());
    sleep(2);
    return 0;
}