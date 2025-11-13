// orphan.c
#include <stdio.h>
#include <stdlib.h> 
#include <unistd.h> //for fork
#include <sys/types.h>  //for pid_t

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        sleep(3);
        printf("Orphan Child Process (PID: %d, New PPID: %d)\n", getpid(), getppid());
    } 
    else {
        printf("Parent Process (PID: %d) exiting immediately\n", getpid());
        exit(0);
    }

    return 0;
}
