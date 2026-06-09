#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <mqueue.h>

#define MQ_NAME "/my_mq"


int main() {
    mqd_t mq = mq_open(MQ_NAME, O_RDONLY);
    if (mq == (mqd_t)-1) {
        perror("mq_open error");
        exit(EXIT_FAILURE);
    }

    printf("消息队列创建成功，准备接收消息...\n");

    char msg[100];
    size_t msg_len;

    for(int i = 0; i < 4; i++){
        msg_len = mq_receive(mq, msg, sizeof(msg), NULL);
        if (msg_len == -1) {
            perror("mq_receive error");
            exit(EXIT_FAILURE);
        }
        msg[msg_len] = '\0';
        printf("接收到消息 #%d: %s\n", i + 1, msg);
    }

    mq_close(mq);
    mq_unlink(MQ_NAME); // 删除消息队列
    return 0;
}