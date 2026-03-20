#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Worker 2 запущен!\n");
    
    sleep(1);
    
    printf("Worker 2: завершаю работу...\n");
    
    return 0;
}