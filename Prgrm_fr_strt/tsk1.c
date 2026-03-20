#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Worker 1 запущен!\n");
    
    sleep(1);
    
    printf("Worker 1: завершаю работу...\n");
    
    return 0;
}