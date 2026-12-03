#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    int x = 10;
    pid_t pid = fork();

    if (pid < 0) {
        perror("Processo não criado");
        exit(1);
    } else if (pid == 0) {
        x = 99;
        printf("[FILHO] Meu PID: %d | PID do pai: %d | x = %d\n",
               getpid(), getppid(), x);
        exit(0);
    } else {
        waitpid(pid, NULL, 0);
        printf("[PAI]   Meu PID: %d | PID do filho: %d | x = %d\n",
               getpid(), pid, x);
    }

    return 0;
}

