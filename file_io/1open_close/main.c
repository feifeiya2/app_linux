#include <stdio.h>
#include "open_close.h"

int main(){
    int fd = open_test();
    if(fd < 0){
        return -1;
    }
    close_test(fd);
    return 0;
}
