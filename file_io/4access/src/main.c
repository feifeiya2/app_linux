#include <stdio.h>
#include "open_close.h"
#include "read.h"
#include <unistd.h>
#include "write.h"

int main(){

    int res;

    res = access("test", F_OK);
    if(res == 0){
        printf("File can be accessed\n");
    }else{
        printf("File cannot be accessed\n");
    }

    res = access("test", R_OK);
    if(res == 0){
        printf("File can be read\n");
    }else{
        printf("File cannot be read\n");
    }

    res = access("test", W_OK);
    if(res == 0){
        printf("File can be written\n");
    }else{
        printf("File cannot be written\n");
    }

    res = access("test", X_OK);
    if(res == 0){
        printf("File can be executed\n");
    }else{
        printf("File cannot be executed\n");
    }


    return 0;
}
