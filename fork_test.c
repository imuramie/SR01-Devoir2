#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    fork() && (fork() || fork());

    printf("Processus : PID = %ld, PPID = %ld\n",
           (long)getpid(), (long)getppid());

    /* Attendre la fin de tous les enfants directs. */
    while (wait(NULL) > 0) {
    }

    return 0;
}
