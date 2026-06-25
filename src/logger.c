#include "logger.h"
#include "utility.h"
#include <stdio.h>
#include <time.h>
#include <string.h>

void writeLog(const char *message) {
    ensureDirectory("logs");
    FILE *fp = fopen("logs/application.log", "a");
    if (!fp) return;
    time_t now = time(NULL);
    char buf[64];
    /* Format: [YYYY-MM-DD HH:MM:SS] */
    strftime(buf, sizeof(buf), "[%Y-%m-%d %H:%M:%S]", localtime(&now));
    fprintf(fp, "%s %s\n", buf, message);
    fclose(fp);
}
