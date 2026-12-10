#include "aes_cbc.h"
#include "aes128.h"
#include "my_string.h"
#include <stdio.h>

void aes128_cbc_encrypt(const char *plaintext, const uint8_t *key,
                        const uint8_t *iv, uint8_t *ciphertext) {
  int pt_len = my_strlen(plaintext);
  int num_blocks = (pt_len / 16) + 1; // Số lượng block cần mã hóa
  int padding_len = 16 * num_blocks - pt_len; // Số lượng byte cần padding

  uint8_t key_copy[16];
  my_cpy(key_copy, key, 16);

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
    } else {
      for (int i = 0; i < 16; i++) {
        block[i] ^= ciphertext[(bk - 1) * 16 +
                               i]; // XOR với ciphertext của block trước đó
      }
    }
    encrypt(block, key_copy, &ciphertext[bk * 16]);
  }
}

void aes128_cbc_decrypt(const uint8_t *ciphertext, const uint8_t *key,
                        const uint8_t *iv, char *plaintext, int ct_len) {
  int num_blocks = ct_len / 16; // Số lượng block cần giải mã
  uint8_t key_copy[16];
  my_cpy(key_copy, key, 16);

  for (int bk = 0; bk < num_blocks; bk++) {
    uint8_t block[16];
    decrypt((uint8_t *)ciphertext + bk * 16, key_copy, block);

    if (bk == 0) {
      for (int i = 0; i < 16; i++) {
        block[i] ^= iv[i]; // XOR với IV cho block đầu tiên
      }
    } else {
      for (int i = 0; i < 16; i++) {
        block[i] ^=
            (uint8_t)ciphertext[(bk - 1) * 16 +
                                i]; // XOR với ciphertext của block trước đó
      }
    }

    for (int i = 0; i < 16; i++) {
      plaintext[bk * 16 + i] = (char)block[i];
    }
  }

  // Loại bỏ các byte padding
  int padding_len = (int)plaintext[num_blocks * 16 - 1];
  if (padding_len >= 1 && padding_len <= 16) {
    plaintext[num_blocks * 16 - padding_len] = '\0';
  } else {
    // Nếu padding không hợp lệ, có thể xử lý lỗi ở đây
    plaintext[num_blocks * 16] = '\0'; // Đảm bảo đóng chuỗi
  }
}
