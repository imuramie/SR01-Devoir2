#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return EXIT_FAILURE;
    }

    if (pid == 0) {

        printf("Fils : PID = %ld, PPID = %ld. Je termine.\n",
               (long)getpid(), (long)getppid());

        return EXIT_SUCCESS;
    }


    printf("Pere : PID = %ld, PID du fils = %ld.\n",
           (long)getpid(), (long)pid);
    printf("Je dors pendant 60 secondes.\n");

    sleep(60);

    if (waitpid(pid, NULL, 0) == -1) {
        perror("waitpid");
        return EXIT_FAILURE;
    }

    printf("Pere : fils recupere, fin du programme.\n");

    return EXIT_SUCCESS;
}
