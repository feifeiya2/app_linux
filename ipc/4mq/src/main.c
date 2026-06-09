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
    struct mq_attr attr;
    attr.mq_flags = 0; // 阻塞模式
    attr.mq_maxmsg = 10; // 最多允许10条消息
    attr.mq_msgsize = 100; // 每条消息最大100字节
    attr.mq_curmsgs = 0; // 当前消息数初始化为0

    mqd_t mq = mq_open(MQ_NAME, O_CREAT | O_WRONLY, 0666, &attr);
    if (mq == (mqd_t)-1) {
        perror("mq_open error");
        exit(EXIT_FAILURE);
    }

    printf("消息队列创建成功，准备发送消息...\n");
    
    char msg[100];

    for(int i = 0; i < 3; i++){
        sprintf(msg, "Hello, this is message #%d, 优先级为10", i + 1);
        if (mq_send(mq, msg, strlen(msg) + 1, 10) == -1) {
            perror("mq_send error");
            exit(EXIT_FAILURE);
        }
    }

    sprintf(msg, "这是一条紧急消息, 优先级为99");
    if (mq_send(mq, msg, strlen(msg) + 1, 99) == -1) {
        perror("mq_send error");
        exit(EXIT_FAILURE);
    }

    printf("消息发送完毕，准备关闭消息队列。\n");

    mq_close(mq);
    return 0;
}