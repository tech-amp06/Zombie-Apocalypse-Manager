#include "manager.h"

int main() {
    setup_sigchld_handler();
    int choice;

    while (1) {
        printf("\n=== " GRN "Zombie Apocalypse Manager" RESET " ===\n");
        printf("1. Scan system for Zombies\n");
        printf("2. Create a managed child (Self-cleaning)\n");
        printf("3. Exit\n");
        printf("Choice: ");
        
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                scan_for_zombies();
                break;
            case 2:
                if (fork() == 0) {
                    printf("  Child: I'll run for 3s then die.\n");
                    sleep(3);
                    exit(0);
                }
                break;
            case 3:
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}