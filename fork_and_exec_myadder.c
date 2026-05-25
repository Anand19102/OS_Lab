// FILE 1 : myadder.c

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <num1> <num2>\n", argv[0]);
        return 1;
    }

    int a = atoi(argv[1]);
    int b = atoi(argv[2]);
    int sum = a + b;

    printf("Sum of %d and %d is %d\n", a, b, sum);

    return 0;
}

//FILE 2: fork_exec.c

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    
    pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    } 
    else if (pid == 0) {
        printf("Child process (PID: %d) executing myadder...\n", getpid());
        
        char *args[] = {"./myadder", "10", "20", NULL};
        
        execvp(args[0], args);
        
        perror("execvp failed");
        exit(1);
    } 
    else {
        printf("Parent process (PID: %d) created child (PID: %d)\n", getpid(), pid);
        wait(NULL);
        printf("Child completed execution.\n");
    }

    return 0;
}