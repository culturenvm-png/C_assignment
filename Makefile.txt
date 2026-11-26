CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -pedantic
SRC     = src/main.c src/fileio.c src/logic.c
OBJ     = $(SRC:.c=.o)
TARGET  = students

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

src/%.o: src/%.c src/student.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
