#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid = fork();

    if (pid == 0) {
        // 子进程：模拟一个需要耗时 3 秒的后台任务
        printf("子进程 (PID: %d)：开始干重活...\n", getpid());
        sleep(3); 
        printf("子进程：干完活了，准备退出。\n");
        exit(88); // 故意返回一个特殊的退出状态码
    } 
    else if (pid > 0) {
        // 父进程
        int status;
        pid_t ret_pid;

        printf("父进程 (PID: %d)：启动子进程，开始非阻塞监控...\n", getpid());

        while (1) {
            // 使用 WNOHANG 进行非阻塞轮询
            ret_pid = waitpid(pid, &status, WNOHANG);

            if (ret_pid == 0) {
                // 子进程还没结束
                printf("父进程：子进程还在跑，我先去刷个网页、处理下传感器数据...\n");
                sleep(1); // 模拟主循环的其他工作
            } 
            else if (ret_pid == pid) {
                // 子进程结束了，成功收尸！
                printf("父进程：成功回收子进程！开始解析它的状态...\n");
                
                if (WIFEXITED(status)) {
                    printf(" -> 子进程属于正常退出，退出码是：%d\n", WEXITSTATUS(status));
                } else if (WIFSIGNALED(status)) {
                    printf(" -> 子进程异常崩溃！杀手信号是：%d\n", WTERMSIG(status));
                }
                break; // 退出主循环
            } 
            else {
                // 出错了
                perror("waitpid error");
                break;
            }
        }
    }

    return 0;
}