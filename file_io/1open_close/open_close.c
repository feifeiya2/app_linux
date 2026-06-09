#include "open_close.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>

int open_test(void)
{
    int fd = open("test.txt", O_WRONLY | O_CREAT, 0666);
    if(fd < 0){
        printf("Failed to open file\n");
        return -1;
    }
    printf("File opened successfully, fd: %d\n", fd);
    return fd;
}

int close_test(int fd)
{
    if(close(fd) < 0){
        printf("Failed to close file\n");
        return -1;
    }
    printf("File closed successfully\n");
    return 1;
}
