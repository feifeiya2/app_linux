#include <stdio.h>
#include "open_close.h"
#include "read.h"

int main(){
    int fd = open_test();
    if(fd < 0){
        return -1;
    }
    read_test(fd, 100);
    close_test(fd);
    return 0;
}
