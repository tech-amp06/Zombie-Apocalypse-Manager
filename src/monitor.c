#include "manager.h"

void scan_for_zombies() {
    DIR *dir;
    struct dirent *entry;
    dir = opendir("/proc");

    if (dir == NULL) {
        perror("Could not open /proc");
        return;
    }

    printf("\n--- " YEL "Current Zombie Scan" RESET " ---\n");
    int found = 0;

    while ((entry = readdir(dir)) != NULL) {
        // Look for directories that are named as numbers (PIDs)
        if (entry->d_name[0] >= '0' && entry->d_name[0] <= '9') {
            char path[256];
            snprintf(path, sizeof(path), "/proc/%s/status", entry->d_name);
            
            FILE *f = fopen(path, "r");
            if (f) {
                char line[256];
                while (fgets(line, sizeof(line), f)) {
                    if (strncmp(line, "State:", 6) == 0) {
                        if (strstr(line, "Z (zombie)")) {
                            printf(RED "[!] ZOMBIE DETECTED: PID %s\n" RESET, entry->d_name);
                            found++;
                        }
                        break;
                    }
                }
                fclose(f);
            }
        }
    }
    if (found == 0) printf(GRN "No system zombies found.\n" RESET);
    closedir(dir);
}