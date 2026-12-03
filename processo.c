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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

int processo(void)
{
    int x = 10;
    pid_t pid = fork();

    if (pid < 0) {
        fprintf(stderr, "Processo não criado [errno %d]: %s\n",
                errno, strerror(errno));
        exit(1);
    } else if (pid == 0) {
        x = 99;
        printf("[FILHO] Meu PID: %d | PID do pai: %d | x = %d\n",
               getpid(), getppid(), x);
        exit(0);
    } else {
        if (waitpid(pid, NULL, 0) < 0) {
            fprintf(stderr, "Erro no waitpid [errno %d]: %s\n",
                    errno, strerror(errno));
            exit(1);
        }
        printf("[PAI]   Meu PID: %d | PID do filho: %d | x = %d\n",
               getpid(), pid, x);
    }

    return 0;
}


