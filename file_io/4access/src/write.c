#include "write.h"
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

int write_test(int fd, const char *buf, size_t len)
{
    ssize_t written_len = write(fd, buf, len);
    if(written_len < 0) {
        perror("write");
        return -1;
    }
    printf("write len = %d\n", written_len);
    printf("write buf = %s\n", buf);
    return 1;
}