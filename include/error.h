#ifndef ERROR_H
#define ERROR_H

typedef enum {
    ERR_OK,
    ERR_MEMORY,
    ERR_FILE,
    ERR_BUS_NOT_FOUND,
    ERR_BOOKING_NOT_FOUND,
    ERR_NO_SEATS
} ErrorCode;

/* Return a human-readable string for an error code */
const char* getErrorMessage(ErrorCode code);

#endif
