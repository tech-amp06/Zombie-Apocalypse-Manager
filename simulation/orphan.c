#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    if (fork() > 0) {
        printf("PARENT: Dying now to leave an orphan...\n");
        exit(0);
    } else {
        printf("CHILD: I am now an orphan. My parent died.\n");
        printf("CHILD: Check my PPID (Parent PID) using 'ps -ef'.\n");
        printf("CHILD: I'll live for 20s then be cleaned by PID 1.\n");
        sleep(20);
        exit(0);
    }
}