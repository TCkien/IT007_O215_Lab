#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

// Khai báo các biến và semaphore
int x1, x2, x3, x4, x5, x6;
int w, v, y, z, ans;
sem_t sem_v, sem_w, sem_y, sem_z;

// Hàm tính w = x1 * x2
void* calculate_w_a(void* arg) {
    printf("Caculating w(a):\n");
    w = x1 * x2;
    printf("w= %d\n", w);
    sem_post(&sem_w); // Báo hiệu rằng w đã được tính
    return NULL;
}

// Hàm tính v = x3 * x4
void* calculate_v_b(void* arg) {
    printf("Caculating v(b):\n");
    v = x3 * x4;
    printf("v= %d\n", v);
    sem_post(&sem_v); // Báo hiệu rằng v đã được tính
    return NULL;
}

// Hàm tính y = v * x5
void* calculate_y_c(void* arg) {
    sem_wait(&sem_v); // Chờ v được tính
    printf("Caculating y(c):\n");
    y = v * x5;
    printf("y_c= %d\n", y);
    sem_post(&sem_y); // Báo hiệu rằng y đã được tính
    sem_post(&sem_v); // Báo hiệu rằng v đã được sử dụng xong 
    return NULL;
}

// Hàm tính z = v * x6
void* calculate_z_d(void* arg) {
    sem_wait(&sem_v); // Chờ v được tính
    printf("Caculating z(d):\n");
    z = v * x6;
    printf("z_d= %d\n", z);
    sem_post(&sem_z); // Báo hiệu rằng z đã được tính
    sem_post(&sem_v); // Báo hiệu rằng v đã được sử dụng xong 
    return NULL;
}

// Hàm tính y = w * y
void* calculate_y_e(void* arg){
   sem_wait(&sem_w); // Chờ w được tính
   sem_wait(&sem_y); // Chờ y được tính
   printf("Caculating y(e):\n");
   y = w * y;
   printf("y_e= %d\n", y);
   sem_post(&sem_w); // Báo hiệu rằng w đã được sử dụng xong 
   sem_post(&sem_y); // Báo hiệu rằng y đã được sử dụng xong 
   return NULL;
}

// Hàm tính z = w * z
void* calculate_z_f(void* arg){
   printf("Caculating z(f):\n");
   z = w * z;
   printf("z_f= %d\n", z);
   return NULL;
}

// Hàm tính ans = y + z
void* calculate_ans(void* arg) {
    sem_wait(&sem_y); // Chờ y được tính
    sem_wait(&sem_z); // Chờ z được tính
    printf("Caculating ans:\n");
    ans = y + z;
    printf("ans = %d\n", ans);
    return NULL;
}

int main() {
    // Khởi tạo các semaphore
    sem_init(&sem_v, 0, 0);
    sem_init(&sem_w, 0, 0);
    sem_init(&sem_y, 0, 0);
    sem_init(&sem_z, 0, 0);

    // Giả định giá trị của các biến đầu vào
    x1 = 2;
    x2 = 3;
    x3 = 4;
    x4 = 5;
    x5 = 6;
    x6 = 7;
    
    printf("Starting caculation\n");
    // Khởi tạo các thread
    pthread_t thread_w, thread_v, thread_y1, thread_z1, thread_y2, thread_z2, thread_ans;
    pthread_create(&thread_w, NULL, calculate_w_a, NULL);
    pthread_create(&thread_v, NULL, calculate_v_b, NULL);
    pthread_create(&thread_y1, NULL, calculate_y_c, NULL);
    pthread_create(&thread_z1, NULL, calculate_z_d, NULL);
    pthread_create(&thread_y2, NULL, calculate_y_e, NULL);
    pthread_create(&thread_z2, NULL, calculate_z_f, NULL);
    pthread_create(&thread_ans, NULL, calculate_ans, NULL);

    // Chờ các thread kết thúc
    pthread_join(thread_w, NULL);
    pthread_join(thread_v, NULL);
    pthread_join(thread_y1, NULL);
    pthread_join(thread_z2, NULL);
    pthread_join(thread_y1, NULL);
    pthread_join(thread_z2, NULL);
    pthread_join(thread_ans, NULL);

    // Hủy các semaphore
    sem_destroy(&sem_v);
    sem_destroy(&sem_w);
    sem_destroy(&sem_y);
    sem_destroy(&sem_z);
    return 0;
}

