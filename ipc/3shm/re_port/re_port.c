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

    struct shared_data* data = mmap(NULL, sizeof(struct shared_data), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (data == MAP_FAILED) {
        perror("mmap error");
    }

    while(data->writable) {
        printf("等待写入数据...\n");
        sleep(1); // 等待写端完成写入
    }
    printf("数据已经写入，准备读取...\n");
    printf("共享内存中的数据是：%s\n", data->text);

    data->writable = 1; 
    
    // 解除映射
    munmap(data, sizeof(struct shared_data));
    close(shm_fd);
    
    return 0;
}