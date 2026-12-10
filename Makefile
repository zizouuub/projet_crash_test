CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -O2
TARGET = crashTech

SRCS = main.c donnee.c year_data.c age_data.c crash_data.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
