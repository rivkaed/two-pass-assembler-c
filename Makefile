CC = gcc
CFLAGS = -Wall -ansi -pedantic
TARGET = assembler
OBJS = main.o macro.o first_step.o second_step.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c macro.h first_step.h second_step.h defs_utils.h
	$(CC) $(CFLAGS) -c main.c

macro.o: macro.c macro.h defs_utils.h
	$(CC) $(CFLAGS) -c macro.c

first_step.o: first_step.c first_step.h defs_utils.h
	$(CC) $(CFLAGS) -c first_step.c

second_step.o: second_step.c second_step.h defs_utils.h
	$(CC) $(CFLAGS) -c second_step.c

clean:
	rm -f $(OBJS) $(TARGET) *.am *.ob *.ent *.ext