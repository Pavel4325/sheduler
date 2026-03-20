#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Worker 3 запущен!\n");
    
    sleep(1);
    
    printf("Worker 3: завершаю работу...\n");
    
    return 0;
}