#include<stdio.h>
#include<unistd.h> //to use fork(),pipe(),read(),write(),clsoe() functions
#include<string.h>
#include<sys/wait.h>  // to use wait()
#include<stdlib.h>

int main()
{
  	int fd[2]; 
    //fd[0] → Read end of pipe,FILE DESCRITOR FOR READING
    // fd[1] → Write end of pipe,FILE DESCRIPTOR FOR WROITING

    
    pid_t pid;
    char write_msg[100];   
    char read_msg[100];

    if(pipe(fd)==-1) // If pipe() returns -1, creation failed.
    {
    	printf("Pipe failed");
    }

    pid = fork();

    if (pid < 0)
    {
        printf("Fork failed");
        return 1;
    }

    else if (pid > 0) 
    {
        close(fd[0]);   // Parent doesn’t need read end
        printf("Enter a message for the child: ");
        fgets(write_msg, sizeof(write_msg), stdin); //scanf stops reading at first space that is why fgets
        write(fd[1], write_msg, strlen(write_msg) + 1); 
        wait(NULL);   
    }

    // Parent closes the read end (fd[0]).Takes input from the user.Sends it through the write end of the pipe (fd[1]). Waits for the child to complete.

    else 
    {
        close(fd[1]);  // Child doesn’t need write end
        read(fd[0], read_msg, sizeof(read_msg));
        printf("Child received: %s\n", read_msg);
        close(fd[0]); 
    }

    // Child closes the write end.Reads the message sent by parent.Displays it.Closes the pipe after reading.
    return 0; 
}