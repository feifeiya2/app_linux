#include "read.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int read_test(int fd, size_t count)
{
    char buf[100] = "";
    ssize_t len = read(fd, buf, count);
    if(len < 0) {
        perror("read");
        return -1;
    }
    printf("read len = %d\n", len);
    printf("read buf = %s\n", buf);
    return 1;
}
