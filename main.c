#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include "bus.h"
#include "booking.h"
#include "admin.h"
#include "config.h"
#include "menu.h"
#include "utility.h"
#include "logger.h"

static volatile sig_atomic_t exitRequested = 0;

static void shutdownApplication(void) {
    saveBookings();
    saveBuses();
    saveConfig();
    destroyBookingModule();
    destroyBusModule();
}

static void handleInterrupt(int signum) {
    (void)signum;
    exitRequested = 1;
    shutdownApplication();
    _Exit(130);
}

int main(void) {
    signal(SIGINT, handleInterrupt);
    signal(SIGTERM, handleInterrupt);

    /* Startup: load config, buses, bookings */
    ensureDirectory("data");
    ensureDirectory("logs");
    ensureDirectory("reports");
    loadConfig();
    initializeBusModule();
    loadBuses();
    initializeBookingModule();
    loadBookings();

    /* Main loop */
    while (1) {
        if (exitRequested) {
            break;
        }
        printf("\nMain Menu:\n");
        printf("1. Customer\n");
        printf("2. Admin\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        int choice = getIntegerInput();
        if (choice == 1) {
            customerMenu();
        } else if (choice == 2) {
            printf("Enter admin password: ");
            int pw = getIntegerInput();
            if (pw == getConfig()->adminPassword) {
                adminMenu();
            } else {
                printf("Incorrect password.\n");
            }
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid selection.\n");
        }
    }

    /* Shutdown: save data and free memory */
    shutdownApplication();
    return 0;
}
