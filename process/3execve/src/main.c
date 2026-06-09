#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char *argv[]){
    char *new_process = "/home/ffy/app_test/process/2fork/build2/2fork";
    execve(new_process, argv, NULL);
    perror("execve");
    return 0;
}
