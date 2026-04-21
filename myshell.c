#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void showPrompt() {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("%s> ", cwd);
}

void showHistory(char history[][1024], int count) {
    for (int i = 0; i < count; i++) {
        printf("%d %s\n", i + 1, history[i]);
    }
}

void handleCd(char command[]) {
    char *path = command + 3;

    if (chdir(path) != 0) {
        printf("Directory not found\n");
    }
}

int main() {
    char command[1024];
    char history[100][1024];
    int historyCount = 0;

    while (1) {
        showPrompt();

        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;

        strcpy(history[historyCount], command);
        historyCount++;

        if (strcmp(command, "exit") == 0) {
            printf("Exiting shell...\n");
            break;
        }

        if (strcmp(command, "history") == 0) {
            showHistory(history, historyCount);
            continue;
        }

        if (strncmp(command, "cd ", 3) == 0) {
            handleCd(command);
            continue;
        }

        system(command);
    }

    return 0;
}