CC=gcc

CFLAGS=-Wall -Wextra -Iinclude

SRC=src/bus.c \
    src/booking.c \
    src/admin.c \
    src/config.c \
    src/logger.c \
    src/error.c \
    src/utility.c \
    src/menu.c

TARGET=bus_booking

all:
	$(CC) main.c $(SRC) $(CFLAGS) -o $(TARGET)

run:
	./$(TARGET)

clean:
	rm -f $(TARGET)