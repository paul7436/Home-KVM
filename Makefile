CC:=gcc
CFLAGS:=-Wall -Wextra -Werror -g -Iinclude
BUILD_DIR:=build
TARGET:=Home-KVM

SRCS:=$(wildcard src/*.c)
OBJS:=$(patsubst src/%.c, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.phony: all clean

