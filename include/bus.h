#ifndef BUS_H
#define BUS_H

typedef enum {
    BUS_AVAILABLE,
    BUS_FULL
} BusStatus;

/* Bus structure with dynamic route string */
typedef struct {
    int busId;
    char *route;
    int totalSeats;
    int availableSeats;
    BusStatus status;
} Bus;

/* Bus module functions */
void initializeBusModule(void);
int addBus(int busId, const char *route, int totalSeats);
int removeBus(int busId);
Bus *findBusById(int busId);
void displayBuses(void);
int getBusCount(void);
int getTotalAvailableSeats(void);
void saveBuses(void);
void loadBuses(void);
void destroyBusModule(void);

#endif
