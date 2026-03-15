#include "manager.h"

void handle_child_death(int sig) {
    // Keep reaping as long as there are dead children
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

void setup_sigchld_handler() {
    struct sigaction sa;
    sa.sa_handler = &handle_child_death;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("Sigaction failed");
        exit(1);
    }
}