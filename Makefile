CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude -MMD -MP -g
LDFLAGS = 

SRC_DIR = src
OBJ_DIR = build
BIN_DIR = bin
TEST_DIR = test

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

TARGET = $(BIN_DIR)/riscv-decoder
TEST_TARGET = $(BIN_DIR)/test-runner

.PHONY: all clean test debug valgrind

all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR) $(OBJ_DIR):
	mkdir -p $@

test: $(TEST_TARGET)
	@echo "Running verification unit tests..."
	./$(TEST_TARGET)

$(TEST_TARGET): $(OBJ_DIR)/decoder.o $(OBJ_DIR)/memory.o $(OBJ_DIR)/test_decoder.o | $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/test_decoder.o: $(TEST_DIR)/test_decoder.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

debug: CFLAGS += -DDEBUG
debug: all

valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET) test/programs/mixed.hex

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

-include $(DEPS)