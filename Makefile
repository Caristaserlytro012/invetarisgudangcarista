CC      = gcc
CFLAGS  = -Wall -Wextra -pedantic -std=c99 -O2
TARGET  = inventaris_gudang
OBJS    = main.o sorting.o searching.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c barang.h sorting.h searching.h
sorting.o: sorting.c sorting.h barang.h
searching.o: searching.c searching.h barang.h

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
