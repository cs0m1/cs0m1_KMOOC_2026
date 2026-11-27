CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -pedantic
TARGET  = rendelo
OBJS    = main.o patient.o medical_center.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: main.c medical_center.h patient.h constants.h
patient.o: patient.c patient.h constants.h
medical_center.o: medical_center.c medical_center.h patient.h constants.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) patients.txt

clean:
	rm -f $(TARGET) $(OBJS) patients_by_age.txt

.PHONY: all run clean
