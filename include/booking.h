#ifndef BOOKING_H
#define BOOKING_H

#include "bus.h"    /* to access Bus and seat info */

typedef struct {
    int bookingId;
    char *passengerName;
    int busId;
    int seatCount;
    double amountPaid;
} Booking;

/* Booking module functions */
void initializeBookingModule(void);
int createBooking(int busId, const char *name, int seats);
Booking *findBookingById(int bookingId);
int cancelBooking(int bookingId);
void displayBookings(void);
int getBookingCount(void);
int getTotalBookedSeats(void);
double getTotalRevenue(void);
void saveBookings(void);
void loadBookings(void);
void destroyBookingModule(void);

#endif
