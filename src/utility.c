#include "utility.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>

char* createString(const char *text) {
    char *ptr = malloc(strlen(text) + 1);
    if (!ptr) {
        printf("Error: Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    strcpy(ptr, text);
    return ptr;
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int getIntegerInput(void) {
    int value;
    while (scanf("%d", &value) != 1) {
        printf("Invalid input. Enter a number: ");
        clearInputBuffer();
    }
    clearInputBuffer();
    return value;
}

int ensureDirectory(const char *path) {
    if (mkdir(path, 0775) == 0) {
        return 1;
    }
    if (errno == EEXIST) {
        return 1;
    }
    return 0;
}
