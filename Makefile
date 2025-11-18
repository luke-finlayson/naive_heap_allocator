CC = gcc
BUILD=build
TARGET = $(BUILD)/app.elf

SRCS = $(wildcard *.c)
HDRS = $(wildcard *.h)

OBJS = $(SRCS:.c=.o)

%.o: %.c $(HDRS)
	$(CC) -Wall -Wextra -Wpedantic -Werror -c $< -o $@

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

clean:
	rm -rf $(OBJS) $(TARGET)
