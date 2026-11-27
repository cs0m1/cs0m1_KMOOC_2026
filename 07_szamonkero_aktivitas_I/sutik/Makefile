CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -pedantic
TARGET  = cookies
OBJS    = main.o cookies.o cookies_array.o

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: main.c constants.h cookies.h cookies_array.h
cookies.o: cookies.c constants.h cookies.h
cookies_array.o: cookies_array.c constants.h cookies.h cookies_array.h

%.o: %.c
	$(CC) $(CFLAGS) -c $<

# a billentyűzetes bemenetet (süti + p) az input.txt adja, így a futás megismételhető
run: $(TARGET)
	./$(TARGET) < input.txt

clean:
	rm -f $(TARGET) $(OBJS)
