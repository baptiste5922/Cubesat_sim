CC      := gcc
CFLAGS  := -Wall -Wextra -Werror -std=c17 -Iinclude
LDFLAGS := -lm
HDRS := include/telemetry.h include/attitude.h
BUILD_DIR := build
TARGET  := $(BUILD_DIR)/cubesat_sim

SRCS    := src/main.c src/telemetry.c src/attitude.c
OBJS    := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $@

$(BUILD_DIR)/%.o: src/%.c $(HDRS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -f $(OBJS) $(TARGET)