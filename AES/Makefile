CC       := gcc
CFLAGS   := -std=c11 -Wall -Wextra -Iinclude
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude

BUILD_DIR := build
SRC_DIR   := src
TEST_DIR  := tests
EX_DIR    := examples

# Các file object dùng chung từ src/
OBJS := $(BUILD_DIR)/gf28.o $(BUILD_DIR)/my_string.o $(BUILD_DIR)/aes128.o

# Các file thực thi
MAIN_BIN := $(BUILD_DIR)/main
TEST_BINS := $(BUILD_DIR)/test_inverse $(BUILD_DIR)/test_sbox $(BUILD_DIR)/test_shiftrows $(BUILD_DIR)/test_mixcolumns $(BUILD_DIR)/test_keyexpansion $(BUILD_DIR)/test_aes128

.PHONY: all run test test-inverse test-sbox test-shiftrows test-mixcolumns test-keyexpansion test-aes128 clean

# Mặc định: build toàn bộ main + tests
all: $(MAIN_BIN) $(TEST_BINS)

# Tạo thư mục build nếu chưa có
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Biên dịch các file nguồn trong src/ thành .o (chỉ build lại khi file đó thay đổi)
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Link chương trình chính
$(MAIN_BIN): $(EX_DIR)/main.cpp $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Link từng file test (test_inverse chỉ cần gf28.o + my_string.o)
$(BUILD_DIR)/test_inverse: $(TEST_DIR)/test_inverse.c $(BUILD_DIR)/gf28.o $(BUILD_DIR)/my_string.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_sbox: $(TEST_DIR)/test_sbox.cpp $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/test_aes128: $(TEST_DIR)/test_aes128.cpp $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/test_shiftrows: $(TEST_DIR)/test_shiftrows.cpp $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/test_mixcolumns: $(TEST_DIR)/test_mixcolumns.cpp $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/test_keyexpansion: $(TEST_DIR)/test_keyexpansion.cpp $(OBJS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@

# --- Các lệnh chạy nhanh ---
run: $(MAIN_BIN)
	./$(MAIN_BIN)

test-inverse: $(BUILD_DIR)/test_inverse
	./$(BUILD_DIR)/test_inverse

test-sbox: $(BUILD_DIR)/test_sbox
	./$(BUILD_DIR)/test_sbox

test-aes128: $(BUILD_DIR)/test_aes128
	./$(BUILD_DIR)/test_aes128

test-shiftrows: $(BUILD_DIR)/test_shiftrows
	./$(BUILD_DIR)/test_shiftrows

test-mixcolumns: $(BUILD_DIR)/test_mixcolumns
	./$(BUILD_DIR)/test_mixcolumns

test-keyexpansion: $(BUILD_DIR)/test_keyexpansion
	./$(BUILD_DIR)/test_keyexpansion

test: test-inverse test-sbox test-shiftrows test-mixcolumns test-keyexpansion test-aes128

clean:
	rm -rf $(BUILD_DIR)/*