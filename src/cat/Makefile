CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
TARGET = s21_cat
SOURCES = s21_cat.c
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all clean rebuild s21_cat

all: $(TARGET)

s21_cat: $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

rebuild: clean all