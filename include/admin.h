#ifndef ADMIN_H
#define ADMIN_H

#include "bus.h"
#include "booking.h"

typedef enum {
    CUSTOMER = 1,
    ADMIN = 2
} UserRole;

/* Admin functions (definitions in src/admin.c) */
void adminMenu(void);
void displayStatistics(void);
void passengerReport(void);
void generateDailyReport(void);
void generateMonthlyReport(void);

#endif
