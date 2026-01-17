#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *thread_function(void *arg) {
    printf("Inside the thread\n");
    pthread_exit(NULL);
}

int main() {
    pthread_t tid;
    pthread_attr_t attr;
    struct sched_param param;
    int detachstate, scope, inheritsched, policy;
    size_t stacksize;

    // Khởi tạo biến thuộc tính
    pthread_attr_init(&attr);

    // Thiết lập trạng thái tách rời cho luồng
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);

    // Thiết lập phạm vi cho luồng
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);

    // Lấy phạm vi của luồng
    pthread_attr_getscope(&attr, &scope);
    printf("Thread scope: %d\n", scope);

    // Thiết lập kích thước ngăn xếp cho luồng
    pthread_attr_setstacksize(&attr, PTHREAD_STACK_MIN);

    // Lấy kích thước ngăn xếp của luồng
    pthread_attr_getstacksize(&attr, &stacksize);
    printf("Thread stack size: %zu\n", stacksize);

    // Thiết lập cách thức kế thừa lịch trình cho luồng
    pthread_attr_setinheritsched(&attr, PTHREAD_EXPLICIT_SCHED);

    // Lấy cách thức kế thừa lịch trình của luồng
    pthread_attr_getinheritsched(&attr, &inheritsched);
    printf("Thread inheritance scheduling: %d\n", inheritsched);

    // Thiết lập thông số lịch trình cho luồng
    pthread_attr_setschedpolicy(&attr, SCHED_FIFO);
    param.sched_priority = 10;  // Đặt ưu tiên lịch trình
    pthread_attr_setschedparam(&attr, &param);

    // Lấy thông số lịch trình của luồng
    pthread_attr_getschedparam(&attr, &param);
    policy = pthread_attr_getschedpolicy(&attr, &policy);
    printf("Thread scheduling policy: %d, priority: %d\n", policy, param.sched_priority);

    // Tạo một luồng mới với thuộc tính được thiết lập
    pthread_create(&tid, &attr, thread_function, NULL);

    // Giải phóng bộ nhớ của biến thuộc tính
    pthread_attr_destroy(&attr);

    printf("Main program exiting\n");

    return 0;
}

