#include "error.h"

const char* getErrorMessage(ErrorCode code) {
    switch (code) {
    case ERR_OK:               return "Success";
    case ERR_MEMORY:           return "Memory allocation failed";
    case ERR_FILE:             return "File operation failed";
    case ERR_BUS_NOT_FOUND:    return "Bus not found";
    case ERR_BOOKING_NOT_FOUND:return "Booking not found";
    case ERR_NO_SEATS:         return "Not enough seats";
    default:                   return "Unknown error";
    }
}
