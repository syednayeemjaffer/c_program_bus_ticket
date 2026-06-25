#include "config.h"
#include "utility.h"
#include <stdio.h>
#include <stdlib.h>

static Config configData;

void loadConfig(void) {
    ensureDirectory("data");
    FILE *fp = fopen("data/config.dat", "rb");
    if (fp) {
        fread(&configData, sizeof(Config), 1, fp);
        fclose(fp);
    } else {
        /* Defaults if no file */
        configData.seatPrice = 750.0;
        configData.adminPassword = 1234;
        saveConfig();
    }
}

void saveConfig(void) {
    ensureDirectory("data");
    FILE *fp = fopen("data/config.dat", "wb");
    if (!fp) {
        printf("Error: cannot write config\n");
        return;
    }
    fwrite(&configData, sizeof(Config), 1, fp);
    fclose(fp);
}

Config* getConfig(void) {
    return &configData;
}
