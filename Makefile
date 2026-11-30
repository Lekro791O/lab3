CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -O2
TARGET = lab3.exe
OBJECTS = main.o deque.o sorting.o file.o
all: $(TARGET)
$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)
main.o: main.c deque.h sorting.h file.h
	$(CC) $(CFLAGS) -c main.c -o main.o
deque.o: deque.c deque.h
	$(CC) $(CFLAGS) -c deque.c -o deque.o
sorting.o: sorting.c sorting.h deque.h
	$(CC) $(CFLAGS) -c sorting.c -o sorting.o
file.o: file.c file.h deque.h
	$(CC) $(CFLAGS) -c file.c -o file.o
clean:
	rm -f *.o $(TARGET)
