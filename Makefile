CC = gcc

OUT ?= ./build
TARGET = $(OUT)/app

SRCS := $(wildcard *.c)
HDRS := $(wildcard *.h)

OBJS := $(patsubst %.c,$(OUT)/%.o,$(SRCS))

$(OUT)/%.o: %.c $(HDRS)
	@mkdir -p $(dir $@)
	$(CC) -Wall -Wextra -Wpedantic -Werror $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	@mkdir -p $(OUT)
	$(CC) -o $(TARGET) $(OBJS)

build:
	make $(TARGET)

.PHONY: debug
debug:
	make clean
	make CFLAGS="-g -O0"

.PHONY: run
run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(OUT)
