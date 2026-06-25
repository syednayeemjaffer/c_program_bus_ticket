#include "admin.h"
#include "config.h"
#include "logger.h"
#include "utility.h"
#include <stdio.h>
#include <time.h>

/* Show aggregate statistics */
void displayStatistics(void) {
    printf("Statistics:\n");
    printf("  Total Buses       : %d\n", getBusCount());
    printf("  Total Bookings    : %d\n", getBookingCount());
    printf("  Total Booked Seats: %d\n", getTotalBookedSeats());
    printf("  Total Available Seats: %d\n", getTotalAvailableSeats());
    printf("  Total Revenue     : ₹%.2f\n", getTotalRevenue());
}

/* Same as displayBookings (all passengers) */
void passengerReport(void) {
    printf("Passenger Report:\n");
    displayBookings();
}

/* Generate a daily report file */
void generateDailyReport(void) {
    ensureDirectory("reports");
    FILE *fp = fopen("reports/daily_report.txt", "w");
    if (!fp) {
        printf("Error: could not write daily report\n");
        return;
    }
    time_t t = time(NULL);
    fprintf(fp, "Date: %s", ctime(&t));  /* ctime adds newline */
    fprintf(fp, "Total Bookings   : %d\n", getBookingCount());
    fprintf(fp, "Total Revenue    : ₹%.2f\n", getTotalRevenue());
    fclose(fp);
    printf("Daily report generated.\n");
}

/* Generate a monthly report file */
void generateMonthlyReport(void) {
    ensureDirectory("reports");
    FILE *fp = fopen("reports/monthly_report.txt", "w");
    if (!fp) {
        printf("Error: could not write monthly report\n");
        return;
    }
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char month[32];
    strftime(month, sizeof(month), "%B %Y", tm_info);
    fprintf(fp, "Month: %s\n", month);
    fprintf(fp, "Total Bookings   : %d\n", getBookingCount());
    fprintf(fp, "Total Revenue    : ₹%.2f\n", getTotalRevenue());
    fclose(fp);
    printf("Monthly report generated.\n");
}

/* Admin menu loop (can be put in menu or main, but here for completeness) */
void adminMenu(void) {
    int choice;
    while (1) {
        printf("\nAdmin Menu:\n");
        printf("1. Add Bus\n");
        printf("2. Remove Bus\n");
        printf("3. Show Statistics\n");
        printf("4. Passenger Report\n");
        printf("5. Generate Daily Report\n");
        printf("6. Generate Monthly Report\n");
        printf("7. Back\n");
        printf("Enter choice: ");
        choice = getIntegerInput();
        if (choice == 7) break;
        switch (choice) {
            case 1: {
                int id, seats;
                char route[100];
                printf("Enter Bus ID: "); id = getIntegerInput();
                printf("Enter Route: "); scanf("%99s", route);
                clearInputBuffer();
                printf("Enter Total Seats: "); seats = getIntegerInput();
                if (addBus(id, route, seats))
                    printf("Bus added.\n");
                else
                    printf("Failed to add bus (duplicate ID?).\n");
                break;
            }
            case 2: {
                int id;
                printf("Enter Bus ID to remove: "); id = getIntegerInput();
                if (removeBus(id))
                    printf("Bus removed.\n");
                else
                    printf("Bus not found.\n");
                break;
            }
            case 3: displayStatistics(); break;
            case 4: passengerReport(); break;
            case 5: generateDailyReport(); break;
            case 6: generateMonthlyReport(); break;
            default: printf("Invalid choice.\n"); break;
        }
    }
}
