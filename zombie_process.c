// zombie.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> //for fork
#include <sys/types.h> //for pid_t
#include <sys/wait.h> //for wait

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        // Child exits immediately
        printf("Child Process (PID: %d) exiting to become zombie\n", getpid());
        exit(0);
    } 
    else {
        // Parent sleeps without waiting
        printf("Parent Process (PID: %d) sleeping, child becomes zombie\n", getpid());
        sleep(5);  // During this time, child is zombie
        wait(NULL); // Collect child and clean zombie
        printf("Parent Process (PID: %d) collected child, zombie cleaned\n", getpid());
    }

    return 0;
}