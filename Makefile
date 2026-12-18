CC:=gcc
CFLAGS:=-Wall -Wextra -Werror -g -Iinclude
BUILD_DIR:=build
TARGET:=Home-KVM
FORMAT_FILES:=$(wildcard src/*.c src/*/*.c include/*.h tests/unit/*.c tests/unit/*.h)

SRCS:=$(wildcard src/*.c src/*/*.c)
OBJS:=$(patsubst src/%.c, $(BUILD_DIR)/%.o, $(SRCS))
# Everything but main.o: Criterion brings its own main().
LIB_OBJS:=$(filter-out $(BUILD_DIR)/main.o, $(OBJS))

UNIT_SRCS:=$(wildcard tests/unit/*.c)
UNIT_BIN:=$(BUILD_DIR)/unit_tests

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

$(UNIT_BIN): $(UNIT_SRCS) $(LIB_OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $(UNIT_SRCS) $(LIB_OBJS) -lcriterion

$(BUILD_DIR):
	mkdir -p $@

test: $(TARGET) $(UNIT_BIN)
	./$(UNIT_BIN)
	./tests/integration/run.sh ./$(TARGET)

format:
	clang-format -i $(FORMAT_FILES)

check-format:
	clang-format --dry-run $(FORMAT_FILES)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all test clean check-format format
