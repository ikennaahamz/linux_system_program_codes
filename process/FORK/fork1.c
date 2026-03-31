#include <stdio.h>      // for printf
#include <sys/types.h>  //
#include <unistd.h>     // for fork, getpid
#include <sys/wait.h>   // for wait

int main() {
    pid_t pid = fork();   // create a new process

    if (pid == 0) {
        // Child process
        printf("Hello from Child!\n");
        printf("Process ID : %d, fork return: %d\n", getpid(), getpid());
    }
    else if (pid > 0) {
       //Parent process
        printf("Hello from Parent!\n");
        printf("Process ID : %d, fork return: %d\n", getpid(), getpid());

        // Wait for child to finish
        // wait(NULL);
    } else {
        // fork() failed
        perror("fork failed");
        return 1;
    }

    return 0;
}