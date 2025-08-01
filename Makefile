CC = gcc
CFLAGS = -Wall -g
TARGET = updatedQueueTakeaway
OBJS = updatedQueueTakeaway.o utility.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

updatedQueueTakeaway.o: updatedQueueTakeaway.c utility.h
	$(CC) $(CFLAGS) -c updatedQueueTakeaway.c

utility.o: utility.c utility.h
	$(CC) $(CFLAGS) -c utility.c

clean:
	rm -f $(OBJS) $(TARGET)

