/*Program to print 1 to 5 using child process and
print 6-10 using parent process */
#include<stdio.h>
#include<sys/types.h>
#include<unistd.h>
#include <sys/wait.h>
int main()
{
        int pid = fork();
        int n;
        if (pid == 0)
                n = 1;
        else
                n = 6;
        if (pid != 0) {
                wait(NULL);
        }
        for(int i = n; i < n + 5; i++){
                printf("%d ", i);
}
printf("\n ");
return 0;
}