#include "aes_cbc.h"
#include "my_string.h"
#include <stdio.h>

int main(void) {
    uint8_t key[16] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c
    };
    uint8_t iv[16] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f
    };

    const char *msg = "Bui Cong Thanh - 20233643 - LTMM Assignment 2 - AES CBC Mode Test";
    size_t msg_len = (size_t)my_strlen(msg);

    uint8_t ciphertext[128];
    char *decrypted = (char *)malloc(128 * sizeof(char));

    // 1. Ma hoa CBC
    size_t ct_len = ((msg_len / 16) + 1) * 16;
    aes128_cbc_encrypt(msg, key, iv, ciphertext);
    printf("Plaintext (%zu bytes): %s\n", msg_len, msg);
    printf("Ciphertext (%zu bytes): ", ct_len);
    for (size_t i = 0; i < ct_len; i++) {
        printf("%02x ", ciphertext[i]);
    }
    printf("\n");

    // 2. Giai ma CBC
    aes128_cbc_decrypt(ciphertext, key, iv, decrypted);
    printf("Decrypted: %s\n", decrypted);

    // 3. Doi chieu ket qua
    if ((size_t)my_strlen(decrypted) != msg_len || my_memcmp(decrypted, msg, msg_len) != 0) {
        printf("test_cbc: FAILED\n");
        return 1;
    }

    printf("test_cbc: PASSED\n");
    return 0;
}