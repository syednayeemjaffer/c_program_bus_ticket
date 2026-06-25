#include "bus.h"
#include "utility.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Internal node for linked list */
typedef struct BusNode {
    Bus bus;
    struct BusNode *next;
} BusNode;

static BusNode *busList = NULL;
static int busCount = 0;

/* Initialize empty bus list */
void initializeBusModule(void) {
    busList = NULL;
    busCount = 0;
}

/* Add a bus; returns 1 on success or 0 on failure (duplicate or OOM) */
int addBus(int busId, const char *route, int totalSeats) {
    if (findBusById(busId) != NULL) {
        /* Duplicate ID */
        return 0;
    }
    BusNode *node = malloc(sizeof(BusNode));
    if (!node) return 0;  /* malloc failed */
    node->bus.busId = busId;
    /* Allocate and copy route string */
    node->bus.route = malloc(strlen(route) + 1);
    if (!node->bus.route) {
        free(node);
        return 0;
    }
    strcpy(node->bus.route, route);
    node->bus.totalSeats = totalSeats;
    node->bus.availableSeats = totalSeats;
    node->bus.status = (totalSeats > 0 ? BUS_AVAILABLE : BUS_FULL);
    node->next = NULL;

    /* Append to linked list */
    if (!busList) {
        busList = node;
    } else {
        BusNode *p = busList;
        while (p->next) p = p->next;
        p->next = node;
    }
    busCount++;
    /* Log the event */
    char msg[100];
    snprintf(msg, sizeof(msg), "Bus added: %d", busId);
    writeLog(msg);
    return 1;
}

/* Remove bus by ID; returns 1 if removed, 0 if not found */
int removeBus(int busId) {
    BusNode *cur = busList, *prev = NULL;
    while (cur && cur->bus.busId != busId) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) return 0;  /* Not found */
    if (prev) prev->next = cur->next;
    else busList = cur->next;
    /* Free resources */
    free(cur->bus.route);
    free(cur);
    busCount--;
    char msg[100];
    snprintf(msg, sizeof(msg), "Bus removed: %d", busId);
    writeLog(msg);
    return 1;
}

/* Find a bus by ID (returns pointer to Bus or NULL if not found) */
Bus *findBusById(int busId) {
    BusNode *p = busList;
    while (p) {
        if (p->bus.busId == busId) {
            return &p->bus;
        }
        p = p->next;
    }
    return NULL;
}

/* Display all buses */
void displayBuses(void) {
    if (busCount == 0) {
        printf("No buses available.\n");
        return;
    }
    printf("Available Buses:\n");
    BusNode *p = busList;
    while (p) {
        printf("  ID: %d, Route: %s, Total Seats: %d, Available: %d\n",
               p->bus.busId, p->bus.route,
               p->bus.totalSeats, p->bus.availableSeats);
        p = p->next;
    }
}

/* Return number of buses */
int getBusCount(void) {
    return busCount;
}

/* Sum of available seats across all buses */
int getTotalAvailableSeats(void) {
    int sum = 0;
    BusNode *p = busList;
    while (p) {
        sum += p->bus.availableSeats;
        p = p->next;
    }
    return sum;
}

/* Save buses to binary file (data/buses.dat) */
void saveBuses(void) {
    ensureDirectory("data");
    FILE *fp = fopen("data/buses.dat", "wb");
    if (!fp) {
        /* fopen returns NULL on error */
        printf("Error: could not save buses data\n");
        return;
    }
    /* Write count and then each bus record */
    fwrite(&busCount, sizeof(busCount), 1, fp);
    BusNode *p = busList;
    while (p) {
        /* Write fields: ID, length of route string, route chars, seats */
        fwrite(&p->bus.busId, sizeof(int), 1, fp);
        int len = strlen(p->bus.route) + 1;
        fwrite(&len, sizeof(int), 1, fp);
        fwrite(p->bus.route, sizeof(char), len, fp);
        fwrite(&p->bus.totalSeats, sizeof(int), 1, fp);
        fwrite(&p->bus.availableSeats, sizeof(int), 1, fp);
        p = p->next;
    }
    fclose(fp);
}

/* Load buses from binary file */
void loadBuses(void) {
    FILE *fp = fopen("data/buses.dat", "rb");
    if (!fp) return; /* No file yet */
    int count;
    fread(&count, sizeof(int), 1, fp);
    for (int i = 0; i < count; i++) {
        int id, len, tot, avail;
        fread(&id, sizeof(int), 1, fp);
        fread(&len, sizeof(int), 1, fp);
        char *route = malloc(len);
        fread(route, sizeof(char), len, fp);
        fread(&tot, sizeof(int), 1, fp);
        fread(&avail, sizeof(int), 1, fp);
        addBus(id, route, tot);
        Bus *b = findBusById(id);
        if (b) {
            b->availableSeats = avail;
            b->status = (avail > 0 ? BUS_AVAILABLE : BUS_FULL);
        }
        free(route);
    }
    fclose(fp);
}

/* Free all allocated memory */
void destroyBusModule(void) {
    BusNode *p = busList;
    while (p) {
        BusNode *n = p->next;
        free(p->bus.route);
        free(p);
        p = n;
    }
    busList = NULL;
    busCount = 0;
}
