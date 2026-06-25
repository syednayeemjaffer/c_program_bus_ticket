#ifndef UTILITY_H
#define UTILITY_H

/* Duplicate a string using malloc */
char* createString(const char *text);

/* Clear remaining chars in stdin line */
void clearInputBuffer(void);

/* Read an integer safely, reprompting on bad input */
int getIntegerInput(void);

/* Ensure a directory exists; returns 1 on success, 0 on failure */
int ensureDirectory(const char *path);

#endif
