CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -O2

TARGET  = quicksort
SRC     = quicksort.c

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $<

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
