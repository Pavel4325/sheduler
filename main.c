#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TASK 100

#define MAX_COMMAND_LENGTH 512 // if you change MAX_CMD_LENGTH, also you should change CMD_FORMAT
#define CMD_FORMAT "%d %511[^\n]"  


typedef struct {
    int delay;      
    char command[MAX_COMMAND_LENGTH]; 
} task_t;

int compare_tasks_time_start (const void *a, const void *b) {
    const task_t *task1 = (const task_t *)a;
    const task_t *task2 = (const task_t *)b;
    return task1->delay - task2->delay;
}

int main (int argc, char *argv[]) {
    FILE *file;
    task_t tasks[MAX_TASK]; 
    
    if (argc != 2) {
        fprintf (stderr, "Использование: %s <файл с заданием>\n", argv[0]);
        exit(1);
    }
    
    file = fopen (argv[1], "r");
    if (file == NULL) {
        perror ("Ошибка открытия файла");
        exit (1);
    }

    int task_count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof (line), file) != NULL && task_count < MAX_TASK) {

        int delay;
        char command[MAX_COMMAND_LENGTH];
        

        
        if (sscanf(line, CMD_FORMAT, &delay, command) == 2) {

            tasks[task_count].delay = delay;
            
            strcpy (tasks[task_count].command, command);
            
            task_count++;
        }
        else {
            fprintf (stderr, "Ошибка формата строки: %s", line);
        }
    }
    
    fclose (file);

    qsort (tasks, task_count, sizeof (task_t), compare_tasks_time_start);
    
    printf ("Отсортированный список задач:\n");

    for (int i = 0; i < task_count; i++) {
        printf ("Через %d сек: %s\n", tasks[i].delay, tasks[i].command);
    }
    
    int start_time = 0; 
    
    for (int i = 0; i < task_count; i++) {

        int current_delay = tasks[i].delay;
        pid_t pid;

        sleep (current_delay - start_time);
        start_time = current_delay;
        
        pid = fork();
        
        if (pid == -1) {
            perror ("Ошибка создания процесса");
            continue;
        }
        
        if (pid == 0) {

            printf ("Запуск через %d сек: %s\n", current_delay, tasks[i].command);
            
            execl ("/bin/sh", "sh", "-c", tasks[i].command, NULL);
            
            perror ("Ошибка выполнения команды");
            exit (1);
        }
        else {

            printf ("Задача %d запущена (PID: %d)\n", i + 1, pid);
        }
    }
    
    while (wait (NULL) > 0) {}
    
    printf("Все задачи завершены.\n");
    return 0;
}