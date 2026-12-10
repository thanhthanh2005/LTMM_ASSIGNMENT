#ifndef AES_cbc_H
#define AES_cbc_H

#include <stdio.h>
#include "aes128.h"

void aes128_cbc_encrypt(
    const char *plaintext,
    const uint8_t key[16],
    const uint8_t iv[16],
    uint8_t *ciphertext
);

void aes128_cbc_decrypt(
    const char *ciphertext,
    const uint8_t key[16],
    const uint8_t iv[16],
    char *plaintext
);

#endif