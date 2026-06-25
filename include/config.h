#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    double seatPrice;
    int adminPassword;
} Config;

/* Configuration load/save */
void loadConfig(void);
void saveConfig(void);
Config* getConfig(void);

#endif
