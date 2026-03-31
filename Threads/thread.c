#include<stdio.h> 
#include<unistd.h>
#include<sys/types.h> 
#include<sys/wait.h>
#include<pthread.h> //needed library for thread

void* routine(void *arg){
printf("Testing thread \n"); return NULL;
}

int main() { //create a variable of type pthread
    pthread_t t1;
//create the thread, the function routine will be used in the thread
    pthread_create(&t1, NULL, &routine, NULL);
//make the main process wait for thread t1.
    pthread_join(t1, NULL);
    return 0;
}