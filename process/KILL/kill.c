#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

int main(void) {
        pid_t pid = fork();
        if (pid < 0) {
                perror("fork failed");
                return 1;
        }

        if (pid == 0) {
                while (1) {
                        printf("Child process running\n");
                        usleep(500000);
                }
        } else {
                int t = 0;

                if (kill(pid, SIGSTOP) == -1) {
                        perror("SIGSTOP failed");
                        return 1;
                }

                do {
                        printf("Time in seconds for execution: ");
                        if (scanf("%d", &t) != 1) {
                                fprintf(stderr, "Invalid input. Exiting.\n");
                                kill(pid, SIGKILL);
                                waitpid(pid, NULL, 0);
                                return 1;
                        }

                        if (t > 0) {
                                if (kill(pid, SIGCONT) == -1) {
                                        perror("SIGCONT failed");
                                        break;
                                }
                                sleep(t);
                                if (kill(pid, SIGSTOP) == -1) {
                                        perror("SIGSTOP failed");
                                        break;
                                }
                        }
                } while (t > 0);

                if (kill(pid, SIGKILL) == -1) {
                        perror("SIGKILL failed");
                }
                waitpid(pid, NULL, 0);
        }

        return 0;
}
