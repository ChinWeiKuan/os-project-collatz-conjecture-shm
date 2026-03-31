# Compile the Collatz conjecture program
CC = gcc
# Compiler flags
CFLAGS = -Wall
# Linker flags
LIBS = 

# Target executable name
TARGET = collatz_shm

all: $(TARGET)

$(TARGET): collatz_shm.c
	$(CC) $(CFLAGS) collatz_shm.c -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)