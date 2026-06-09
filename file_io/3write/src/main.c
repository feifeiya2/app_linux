#include <stdio.h>
#include "open_close.h"
#include "read.h"
#include <unistd.h>
#include "write.h"

int main(){
    int fd = open_test();
    if(fd < 0){
        return -1;
    }
    write_test(fd, "Hello, ffy!\n", sizeof("Hello, ffy!\n") - 1);
    lseek(fd, 0, SEEK_SET); 
    read_test(fd, 30);
    close_test(fd);
    return 0;
}
