#include "menu.h"
#include "bus.h"
#include "booking.h"
#include "utility.h"
#include <stdio.h>

static void cust_displayBuses() { displayBuses(); }
static void cust_bookTicket() {
    char name[100];
    int busId, seats;
    printf("Passenger Name: ");
    scanf("%99s", name);
    clearInputBuffer();
    printf("Bus ID: ");
    busId = getIntegerInput();
    printf("Seat Count: ");
    seats = getIntegerInput();
    int id = createBooking(busId, name, seats);
    if (id != -1) {
        printf("Booked successfully (ID = %d)\n", id);
    } else {
        printf("Booking failed.\n");
    }
}
static void cust_displayBookings() { displayBookings(); }
static void cust_searchBooking() {
    printf("Enter Booking ID: ");
    int id = getIntegerInput();
    Booking *b = findBookingById(id);
    if (b) {
        printf("ID %d: %s, Bus %d, Seats %d\n",
               b->bookingId, b->passengerName, b->busId, b->seatCount);
    } else {
        printf("Booking not found.\n");
    }
}
static void cust_cancelBooking() {
    printf("Enter Booking ID: ");
    int id = getIntegerInput();
    if (cancelBooking(id))
        printf("Cancelled.\n");
    else
        printf("Booking not found.\n");
}

void customerMenu(void) {
    MenuHandler options[] = {
        cust_displayBuses,
        cust_bookTicket,
        cust_displayBookings,
        cust_searchBooking,
        cust_cancelBooking
    };
    int choice;
    while (1) {
        printf("\nCustomer Menu:\n");
        printf("1. Display Buses\n");
        printf("2. Book Ticket\n");
        printf("3. Display Bookings\n");
        printf("4. Search Booking\n");
        printf("5. Cancel Booking\n");
        printf("6. Back\n");
        printf("Enter choice: ");
        choice = getIntegerInput();
        if (choice == 6) break;
        if (choice >= 1 && choice <= 5) {
            /* Call the function-pointer handler */
            options[choice - 1]();
        } else {
            printf("Invalid choice.\n");
        }
    }
}
