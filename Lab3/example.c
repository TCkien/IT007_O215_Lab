#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void sigint_handler(int signum) {
    printf("\nYou pressed CTRL+C! Goodbye!\n");
    exit(0);
}

int main() {
    // In ra dòng chữ chào mừng
    printf("Welcome to IT007, I am <your_Student_ID>!\n");

    // Mở tệp abcd.txt bằng vim editor
    system("vim abcd.txt");

    // Đăng ký bộ xử lý tín hiệu cho SIGINT (CTRL+C)
    signal(SIGINT, sigint_handler);

    // Vòng lặp vô hạn để chương trình tiếp tục chạy cho đến khi người dùng nhấn CTRL+C
    while (1) {
        sleep(1); // Chờ 1 giây
    }

    return 0;
}
