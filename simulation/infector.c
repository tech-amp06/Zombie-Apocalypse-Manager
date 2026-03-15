#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    printf("INFECTOR: Starting up. Creating 3 zombies...\n");
    
    for (int i = 0; i < 3; i++) {
        if (fork() == 0) {
            // Child dies immediately
            exit(0); 
        }
    }

    printf("INFECTOR: Zombies created. I will sleep for 60s.\n");
    printf("INFECTOR: Run the Manager to see me in the list!\n");
    sleep(60); 
    return 0;
}