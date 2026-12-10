#ifndef AES_cbc_H
#define AES_cbc_H

#include "aes128.h"
#include <stdio.h>

void aes128_cbc_encrypt(const char *plaintext, const uint8_t *key,
                        const uint8_t *iv, uint8_t *ciphertext);

void aes128_cbc_decrypt(const uint8_t *ciphertext, const uint8_t *key,
                        const uint8_t *iv, char *plaintext, int ct_len);

#endif