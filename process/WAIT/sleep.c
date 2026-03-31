#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(void)
{
    pid_t pid;

    pid = fork();
    if (pid < 0) {            /* error */
        perror("fork");
        return 1;
    }

    if (pid == 0)             /* child */
        sleep(1);

    printf("parent PID: %d, my PID: %d\n",
           (int)getppid(), (int)getpid());
    return 0;
}