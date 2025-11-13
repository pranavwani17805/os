/*A system call is a way for a program (user-space) to request a service from the operating system (kernel-space).Programs cannot directly access hardware or perform critical operations like creating processes, reading files, allocating memory.They use system calls to ask the OS to do these tasks safely.*

/*Fork is a method to create a process which bcomes the child process of the caller.To disinguish bw parent and child return value of fork can be seen 
1. Negative value(Creation of child process unsucessful)
2. 0 value (We are inside the child process ie. code is running in the child process)
2. Positive value (We are inside the parent process ie. code is running in the parent process)

/*
        |------Parent and child run concurrently 
Fork --
        |------Parent waits for child to finish 
        (once child calls exit its resources are deallocated exit status is recived by parent,along wth childs pid and parent cleans the entry from proces table)


Suppose parent and child run concurrently 

ZOMBIE PROCESS 
It is a process which has finished its execution but its entry has not being removed from the process table becuase parent hasnt read the exit status via wait call


    (p) |--- parent is executing (execute())
Fork ---
    (c) |--- exit()
             child process finishes execution,resources are deallocated but parent doesnt call wait() so process is dead but entry still there in process table ->zombie process


ORPHAN PROCESS
It is a process whose parent process has terminated or exited before it 

             parent finishes execution,doesnt call wait but child is still running - child becomes orphan process
    (p) |--- exit() 
Fork ---
    (c) |--- child is executing (execute())


WHAT HAPPENS TO ORPHAN AND ZOMBIE PRCOESSES
    Orphan process get adopted by higher level process called init(),it then acts as parent and removes the entry of that orphan process

    Zombie process - Eventually parents also finshes execution and calls exit so zombie process then becomes orphan process and is then handled the same way 

*/

// even_odd.c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> //for fork
#include <sys/types.h> //for pid_t data type
#include <sys/wait.h> //for wait()

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        // Child prints odd numbers
        printf("Child Process (PID: %d) printing odd numbers:\n", getpid());
        for(int i = 1; i <= 10; i += 2)
            printf("%d ", i);
        printf("\n");
    } 
    else {
        // Parent prints even numbers
        printf("Parent Process (PID: %d) printing even numbers:\n", getpid());
        for(int i = 2; i <= 10; i += 2)
            printf("%d ", i);
        printf("\n");

        wait(NULL); // wait for child to finish
    }

    return 0;
}

//sort ascending - descending

// #include<stdio.h>
// #include<sys/wait.h>
// #include<unistd.h>
// int main() {
//     int arr[] = {8, 10, 9, 6, 7};
//     int n = 5, i, j, temp;
//     pid_t pid = fork();  // Create a new process
//     if (pid < 0) {       // Check if fork failed
//         printf("Fork failed\n");
//         return 1;
//     }
//     if (pid == 0) {          // Child process: sorts array in descending order
//         for(i = 0; i < n-1; i++) {
//             for(j = 0; j < n-i-1; j++) {
//                 if (arr[j] < arr[j+1]) {
//                     temp = arr[j];
//                     arr[j] = arr[j+1];
//                     arr[j+1] = temp; } } }
//         printf("Child (descending): ");     // Display sorted array by child
//         for(i = 0; i < n; i++) {
//             printf("%d ", arr[i]);
//         }
//         printf("\n");
//     }
//     else {     // Parent process: waits for child, then sorts ascending
//         wait(NULL);    // Wait until child finishes
//         for(i = 0; i < n-1; i++) {
//             for(j = 0; j < n-i-1; j++) {
//                 if (arr[j] > arr[j+1]) {
//                     temp = arr[j];
//                     arr[j] = arr[j+1];
//                     arr[j+1] = temp; } } }
//         printf("Parent (ascending): ");      // Display sorted array by parent
//         for(i = 0; i < n; i++) {
//             printf("%d ", arr[i]);
//         }
//         printf("\n"); }
//     return 0; }
