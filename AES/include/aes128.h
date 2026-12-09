#ifndef AES128_H
#define AES128_H

typedef unsigned char uint8_t;

void input_to_matrix(uint8_t matrix[4][4], uint8_t input[16]);

void matrix_to_output(uint8_t output[16], uint8_t matrix[4][4]);

void print_matrix(uint8_t matrix[4][4]);

void print_hex(const char *label, const uint8_t *data, int len);

void addRoundkey(uint8_t matrix[4][4], uint8_t roundkey[4][4]);

uint8_t sbox(uint8_t a);

uint8_t inv_sbox(uint8_t a);

void subBytes(uint8_t input[4][4]);

void inv_subBytes(uint8_t state[4][4]);

void ShiftRows(uint8_t state[4][4]);

void inv_ShiftRows(uint8_t state[4][4]);

void MixColumns(uint8_t state[4][4]);

void inv_MixColumns(uint8_t state[4][4]);

void key_expansion(uint8_t key[16], uint8_t subkeys[11][4][4]);

void encrypt(uint8_t plaintext[16], uint8_t key[16], uint8_t ciphertext[16]);

void decrypt(uint8_t ciphertext[16], uint8_t key[16], uint8_t plaintext[16]);

void encrypt_print(uint8_t plaintext[16], uint8_t key[16], uint8_t ciphertext[16]);

void decrypt_print(uint8_t ciphertext[16], uint8_t key[16], uint8_t plaintext[16]);

#endif