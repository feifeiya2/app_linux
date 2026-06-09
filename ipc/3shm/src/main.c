#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>

#define SHM_NAME "/my_shm"

struct shared_data {
    int writable;
    char text[100];
};

int main() {
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        perror("shm_open error");
        exit(EXIT_FAILURE);
    }

    ftruncate(shm_fd, sizeof(struct shared_data));

    struct shared_data* data = mmap(NULL, sizeof(struct shared_data), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (data == MAP_FAILED) {
        perror("mmap error");
    }

    data->writable = 1;
    // 模拟写入数据
    snprintf(data->text, sizeof(data->text), "Hello from shared memory!");
    data->writable = 0; // 写入完成，设置为不可写
    
    // 解除映射
    munmap(data, sizeof(struct shared_data));
    close(shm_fd);
    
    return 0;
}