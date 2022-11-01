
CC = gcc
CFLAGS = -Wall -std=c99 -g
OBJFILES = operations.o dict.o main.o grafo.o Path_Finder.o LinkedList.o heap.o
TARGET = wrdmttns

all: $(TARGET)

$(TARGET): $(OBJFILES)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJFILES)

clean:
	rm -f $(OBJFILES) $(TARGET) *~
