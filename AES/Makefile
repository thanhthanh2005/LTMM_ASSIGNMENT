CC       := gcc
CFLAGS   := -std=c11 -Wall -Wextra -Iinclude

BUILD_DIR    := build
SRC_DIR      := src
TEST_DIR     := tests
ENC_TEST_DIR := $(TEST_DIR)/encrypt
DEC_TEST_DIR := $(TEST_DIR)/decrypt
CBC_TEST_DIR := $(TEST_DIR)/cbc
EX_DIR       := examples

# Các file object dùng chung từ src/
OBJS := $(BUILD_DIR)/gf28.o $(BUILD_DIR)/my_string.o $(BUILD_DIR)/aes128.o $(BUILD_DIR)/aes_cbc.o

# Các file thực thi
MAIN_BIN := $(BUILD_DIR)/main
ENC_BINS := $(BUILD_DIR)/test_inverse $(BUILD_DIR)/test_sbox $(BUILD_DIR)/test_shiftrows \
            $(BUILD_DIR)/test_mixcolumns $(BUILD_DIR)/test_keyexpansion $(BUILD_DIR)/test_encrypt
DEC_BINS := $(BUILD_DIR)/test_inv_sbox $(BUILD_DIR)/test_inv_subBytes $(BUILD_DIR)/test_inv_shiftrows \
            $(BUILD_DIR)/test_inv_mixcolumns $(BUILD_DIR)/test_decrypt
CBC_BINS := $(BUILD_DIR)/test_cbc

.PHONY: all run encrypt decrypt cbc test clean \
        test-inverse test-sbox test-shiftrows test-mixcolumns test-keyexpansion test-encrypt \
        test-inv-sbox test-inv-subbytes test-inv-shiftrows test-inv-mixcolumns test-decrypt \
        test-cbc

# Mặc định: build toàn bộ main + tất cả tests
all: $(MAIN_BIN) $(ENC_BINS) $(DEC_BINS) $(CBC_BINS)

# Tạo thư mục build nếu chưa có
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Biên dịch các file nguồn trong src/ thành .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Link chương trình chính
$(MAIN_BIN): $(EX_DIR)/main.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

# --- Link các file test Encrypt ---
$(BUILD_DIR)/test_inverse: $(ENC_TEST_DIR)/test_inverse.c $(BUILD_DIR)/gf28.o $(BUILD_DIR)/my_string.o | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_sbox: $(ENC_TEST_DIR)/test_sbox.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_shiftrows: $(ENC_TEST_DIR)/test_shiftrows.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_mixcolumns: $(ENC_TEST_DIR)/test_mixcolumns.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_keyexpansion: $(ENC_TEST_DIR)/test_keyexpansion.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_encrypt: $(ENC_TEST_DIR)/test_encrypt.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

# --- Link các file test Decrypt ---
$(BUILD_DIR)/test_inv_sbox: $(DEC_TEST_DIR)/test_inv_sbox.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_inv_subBytes: $(DEC_TEST_DIR)/test_inv_subBytes.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_inv_shiftrows: $(DEC_TEST_DIR)/test_inv_shiftrows.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_inv_mixcolumns: $(DEC_TEST_DIR)/test_inv_mixcolumns.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/test_decrypt: $(DEC_TEST_DIR)/test_decrypt.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

# --- Link file test CBC ---
$(BUILD_DIR)/test_cbc: $(CBC_TEST_DIR)/test_cbc.c $(OBJS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $^ -o $@

# --- Các lệnh chạy nhanh ---
run: $(MAIN_BIN)
	./$(MAIN_BIN)

test-inverse: $(BUILD_DIR)/test_inverse
	./$(BUILD_DIR)/test_inverse

test-sbox: $(BUILD_DIR)/test_sbox
	./$(BUILD_DIR)/test_sbox

test-shiftrows: $(BUILD_DIR)/test_shiftrows
	./$(BUILD_DIR)/test_shiftrows

test-mixcolumns: $(BUILD_DIR)/test_mixcolumns
	./$(BUILD_DIR)/test_mixcolumns

test-keyexpansion: $(BUILD_DIR)/test_keyexpansion
	./$(BUILD_DIR)/test_keyexpansion

test-encrypt: $(BUILD_DIR)/test_encrypt
	./$(BUILD_DIR)/test_encrypt

test-inv-sbox: $(BUILD_DIR)/test_inv_sbox
	./$(BUILD_DIR)/test_inv_sbox

test-inv-subbytes: $(BUILD_DIR)/test_inv_subBytes
	./$(BUILD_DIR)/test_inv_subBytes

test-inv-shiftrows: $(BUILD_DIR)/test_inv_shiftrows
	./$(BUILD_DIR)/test_inv_shiftrows

test-inv-mixcolumns: $(BUILD_DIR)/test_inv_mixcolumns
	./$(BUILD_DIR)/test_inv_mixcolumns

test-decrypt: $(BUILD_DIR)/test_decrypt
	./$(BUILD_DIR)/test_decrypt

test-cbc: $(BUILD_DIR)/test_cbc
	./$(BUILD_DIR)/test_cbc

encrypt: test-inverse test-sbox test-shiftrows test-mixcolumns test-keyexpansion test-encrypt

decrypt: test-inv-sbox test-inv-subbytes test-inv-shiftrows test-inv-mixcolumns test-decrypt

cbc: test-cbc

test: encrypt decrypt cbc

clean:
	rm -rf $(BUILD_DIR)/*