CC:=gcc
CFLAGS:=-Wall -Wextra -Werror -g -Iinclude
BUILD_DIR:=build
TARGET:=Home-KVM
FORMAT_FILES:=$(wildcard src/*.c include/*.h)

SRCS:=$(wildcard src/*.c)
OBJS:=$(patsubst src/%.c, $(BUILD_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR):
	mkdir -p $@

format:
	clang-format -i $(FORMAT_FILES)

check-format:
	clang-format --dry-run $(FORMAT_FILES)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.phony: all clean check-format format

