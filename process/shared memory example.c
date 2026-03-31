#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <unistd.h>

#define SHM_NAME "/my_shm"

int main() {
    int shm_fd;
    int *shared_int;

    /* Create shared memory object */
    shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        perror("shm_open");
        exit(EXIT_FAILURE);
    }

    /* Set size to hold one integer */
    if (ftruncate(shm_fd, sizeof(int)) == -1) {
        perror("ftruncate");
        exit(EXIT_FAILURE);
    }

    /* Map shared memory */
    shared_int = mmap(0, sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0); 
    if (shared_int == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();

    if (pid == 0) {
        sleep(1);
        printf("Child: read value = %d\n", *shared_int);
        *shared_int = 200;
    } else {
        *shared_int = 100;
        printf("Parent: initialized value to %d\n", *shared_int);
        wait(NULL);
        printf("Parent: after child, value = %d\n", *shared_int);
        munmap(shared_int, sizeof(int));
        shm_unlink(SHM_NAME);
    }

    return 0;
}