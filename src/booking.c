#include "booking.h"
#include "bus.h"
#include "config.h"
#include "utility.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Internal node for bookings list */
typedef struct BookingNode {
    Booking booking;
    struct BookingNode *next;
} BookingNode;

static BookingNode *bookingList = NULL;
static int bookingCount = 0;
static int nextBookingId = 1001;
static int totalCancelled = 0;

void initializeBookingModule(void) {
    bookingList = NULL;
    bookingCount = 0;
    nextBookingId = 1001;
    totalCancelled = 0;
}

int createBooking(int busId, const char *name, int seats) {
    Bus *bus = findBusById(busId);
    if (!bus) {
        printf("Error: Bus %d not found\n", busId);
        return -1;
    }
    if (seats > bus->availableSeats) {
        printf("Error: Not enough seats\n");
        return -1;
    }
    BookingNode *node = malloc(sizeof(BookingNode));
    if (!node) return -1;  /* malloc failed */
    node->booking.bookingId = nextBookingId++;
    /* Duplicate passenger name */
    node->booking.passengerName = malloc(strlen(name) + 1);
    if (!node->booking.passengerName) {
        free(node);
        return -1;
    }
    strcpy(node->booking.passengerName, name);
    node->booking.busId = busId;
    node->booking.seatCount = seats;
    /* Calculate payment using config's seatPrice */
    node->booking.amountPaid = seats * getConfig()->seatPrice;
    /* Deduct seats from bus */
    bus->availableSeats -= seats;
    if (bus->availableSeats <= 0) bus->status = BUS_FULL;
    node->next = NULL;

    /* Append to linked list */
    if (!bookingList) {
        bookingList = node;
    } else {
        BookingNode *p = bookingList;
        while (p->next) p = p->next;
        p->next = node;
    }
    bookingCount++;
    /* Log booking creation */
    char msg[100];
    snprintf(msg, sizeof(msg), "Booking Created: %d", node->booking.bookingId);
    writeLog(msg);
    return node->booking.bookingId;
}

Booking *findBookingById(int bookingId) {
    BookingNode *p = bookingList;
    while (p) {
        if (p->booking.bookingId == bookingId) {
            return &p->booking;
        }
        p = p->next;
    }
    return NULL;
}

int cancelBooking(int bookingId) {
    BookingNode *cur = bookingList, *prev = NULL;
    while (cur && cur->booking.bookingId != bookingId) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) return 0;  /* Not found */
    /* Restore seats to bus */
    Bus *bus = findBusById(cur->booking.busId);
    if (bus) {
        bus->availableSeats += cur->booking.seatCount;
        if (bus->availableSeats > 0) bus->status = BUS_AVAILABLE;
    }
    free(cur->booking.passengerName);
    if (prev) prev->next = cur->next;
    else bookingList = cur->next;
    free(cur);
    bookingCount--;
    totalCancelled++;
    /* Log cancellation */
    char msg[100];
    snprintf(msg, sizeof(msg), "Booking Cancelled: %d", bookingId);
    writeLog(msg);
    return 1;
}

void displayBookings(void) {
    if (bookingCount == 0) {
        printf("No bookings found.\n");
        return;
    }
    printf("Bookings:\n");
    BookingNode *p = bookingList;
    while (p) {
        printf("  ID: %d, Name: %s, Bus: %d, Seats: %d, Paid: ₹%.2f\n",
               p->booking.bookingId,
               p->booking.passengerName,
               p->booking.busId,
               p->booking.seatCount,
               p->booking.amountPaid);
        p = p->next;
    }
}

int getBookingCount(void) {
    return bookingCount;
}

int getTotalBookedSeats(void) {
    int sum = 0;
    BookingNode *p = bookingList;
    while (p) {
        sum += p->booking.seatCount;
        p = p->next;
    }
    return sum;
}

double getTotalRevenue(void) {
    double sum = 0.0;
    BookingNode *p = bookingList;
    while (p) {
        sum += p->booking.amountPaid;
        p = p->next;
    }
    return sum;
}

/* Save bookings (and nextBookingId) to data/bookings.dat */
void saveBookings(void) {
    ensureDirectory("data");
    FILE *fp = fopen("data/bookings.dat", "wb");
    if (!fp) {
        printf("Error: could not save bookings\n");
        return;
    }
    fwrite(&bookingCount, sizeof(int), 1, fp);
    fwrite(&nextBookingId, sizeof(int), 1, fp);
    BookingNode *p = bookingList;
    while (p) {
        int id = p->booking.bookingId;
        char nameBuf[100];
        strncpy(nameBuf, p->booking.passengerName, 99);
        nameBuf[99] = '\0';
        int len = strlen(nameBuf) + 1;
        fwrite(&id, sizeof(int), 1, fp);
        fwrite(&len, sizeof(int), 1, fp);
        fwrite(nameBuf, sizeof(char), len, fp);
        fwrite(&p->booking.busId, sizeof(int), 1, fp);
        fwrite(&p->booking.seatCount, sizeof(int), 1, fp);
        fwrite(&p->booking.amountPaid, sizeof(double), 1, fp);
        p = p->next;
    }
    fclose(fp);
}

/* Load bookings and rebuild seat counts */
void loadBookings(void) {
    FILE *fp = fopen("data/bookings.dat", "rb");
    if (!fp) return;
    int count;
    fread(&count, sizeof(int), 1, fp);
    fread(&nextBookingId, sizeof(int), 1, fp);
    for (int i = 0; i < count; i++) {
        int id, len, busId, seats;
        double paid;
        fread(&id, sizeof(int), 1, fp);
        fread(&len, sizeof(int), 1, fp);
        char nameBuf[100];
        fread(nameBuf, sizeof(char), len, fp);
        fread(&busId, sizeof(int), 1, fp);
        fread(&seats, sizeof(int), 1, fp);
        fread(&paid, sizeof(double), 1, fp);
        BookingNode *node = malloc(sizeof(BookingNode));
        if (!node) continue;
        node->booking.bookingId = id;
        node->booking.passengerName = malloc(len);
        strcpy(node->booking.passengerName, nameBuf);
        node->booking.busId = busId;
        node->booking.seatCount = seats;
        node->booking.amountPaid = paid;
        node->next = NULL;
        if (!bookingList) bookingList = node;
        else {
            BookingNode *p2 = bookingList;
            while (p2->next) p2 = p2->next;
            p2->next = node;
        }
        bookingCount++;
    }
    fclose(fp);
    /* Recompute available seats */
    BookingNode *p3 = bookingList;
    while (p3) {
        Bus *bus = findBusById(p3->booking.busId);
        if (bus) {
            bus->availableSeats -= p3->booking.seatCount;
            if (bus->availableSeats <= 0) {
                bus->availableSeats = 0;
                bus->status = BUS_FULL;
            } else {
                bus->status = BUS_AVAILABLE;
            }
        }
        p3 = p3->next;
    }
}

/* Free all booking memory */
void destroyBookingModule(void) {
    BookingNode *p = bookingList;
    while (p) {
        BookingNode *n = p->next;
        free(p->booking.passengerName);
        free(p);
        p = n;
    }
    bookingList = NULL;
    bookingCount = 0;
}
