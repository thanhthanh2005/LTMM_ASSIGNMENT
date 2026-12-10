#include "aes_cbc.h"
#include "aes128.h"
#include <stdio.h>

void aes128_cbc_encrypt(
    const char* plaintext,
    const uint8_t key[16],
    const uint8_t iv[16],
    uint8_t *ciphertext
) {
    int pt_len = my_strlen(plaintext);
    int num_blocks = (pt_len / 16) + 1; // Số lượng block cần mã hóa
    int padding_len = 16 * num_blocks - pt_len; // Số lượng byte cần padding

    for (int bk = 0; bk < num_blocks; bk++) {
        uint8_t block[16];
        for (int i = 0; i < 16; i++) {
            if (bk * 16 + i < pt_len) {
                block[i] = (uint8_t)plaintext[bk * 16 + i];
            } else {
                block[i] = (uint8_t)padding_len; // Padding theo số lượng byte thiếu
            }
        }
        // Thực hiện mã hóa block
        if (bk == 0) {
            for (int i = 0; i < 16; i++) {
                block[i] ^= iv[i]; // XOR với IV cho block đầu tiên
            }
        }
        encrypt(block, key, ciphertext[bk * 16]);
    }
}

void aes128_cbc_decrypt(
    const char* ciphertext,
    const uint8_t key[16],
    const uint8_t iv[16],
    char *plaintext
) {
    int ct_len = my_strlen(ciphertext);
    int num_blocks = ct_len / 16; // Số lượng block cần giải mã

    for (int bk = 0; bk < num_blocks; bk++) {
        uint8_t block[16];
        decrypt((uint8_t)ciphertext + bk * 16, key, block);

        if (bk == 0) {
            for (int i = 0; i < 16; i++) {
                block[i] ^= iv[i]; // XOR với IV cho block đầu tiên
            }
        } else {
            for (int i = 0; i < 16; i++) {
                block[i] ^= (uint8_t)ciphertext[(bk - 1) * 16 + i]; // XOR với ciphertext của block trước đó
            }
        }

        for (int i = 0; i < 16; i++) {
            plaintext[bk * 16 + i] = (char)block[i];
        }
    }

    // Xử lý padding - loại bỏ các byte padding
    int padding_len = (int)plaintext[num_blocks * 16 - 1];
    plaintext[num_blocks * 16 - padding_len] = '\0'; // Thêm ký tự null để kết thúc chuỗi
}

