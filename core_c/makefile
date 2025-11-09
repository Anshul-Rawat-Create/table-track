CC = gcc
CFLAGS = -fPIC -shared -Wall -O2
INCLUDE = -I./include
SRCS = hash_table.c heap.c queue.c priority_queue.c order.c tabletrack_core.c
TARGET = ../backend/core_c/lib/libtabletrack.so

$(TARGET): $(SRCS)
	mkdir -p ../backend/core_c/lib
	$(CC) $(CFLAGS) $(INCLUDE) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)