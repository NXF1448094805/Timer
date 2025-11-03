#include "timer.h"
#include <signal.h>
#include <unistd.h>

using namespace std;

bool running = true;

void handle_signal(int sig) {
    running = false;
}

int main() {
    // 注册信号处理函数，用于优雅退出
    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);

    int epfd = epoll_create1(0);  // 使用更现代的 epoll_create1
    if (epfd == -1) {
        perror("epoll_create1 failed");
        return 1;
    }

    unique_ptr<Timer> timer = make_unique<Timer>();

    int i = 0;

    timer->AddTimeout(1000, [&](TimerTask* task) {
        cout << Timer::GetTick() << " addtime:" << task->AddTime() << " revoked times:" << ++i << endl;
    });
    timer->AddTimeout(2000, [&](TimerTask* task) {
        cout << Timer::GetTick() << " addtime:" << task->AddTime() << " revoked times:" << ++i << endl;
    });
    timer->AddTimeout(3000, [&](TimerTask* task) {
        cout << Timer::GetTick() << " addtime:" << task->AddTime() << " revoked times:" << ++i << endl;
    });

    auto task = timer->AddTimeout(2100, [&](TimerTask* task) {
        cout << Timer::GetTick() << " addtime:" << task->AddTime() << " revoked times:" << ++i << endl;
    });
    timer->DelTimeout(task);

    cout << "now time:" << Timer::GetTick() << endl;
    epoll_event ev[64] = {};

    while(running) {  // 使用 running 标志控制循环
        int wait_time = timer->WaitTime();
        cout << "waittime:" << wait_time << endl;
        
        int n = epoll_wait(epfd, ev, 64, wait_time);
        
        if (n == -1) {
            if (errno == EINTR) continue;  // 处理信号中断
            perror("epoll_wait failed");
            break;
        }

        uint64_t now = Timer::GetTick();
        for (int i = 0; i < n; i++) {
            // 处理 I/O 事件
        }
        timer->Update(now);
    }

    close(epfd);  // 关闭 epoll 实例
    return 0;
}