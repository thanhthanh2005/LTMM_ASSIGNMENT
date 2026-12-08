#include "aes128.h"
#include <stdio.h>

int main() {
    uint8_t input[16], key[16], output[16];
    uint8_t state[4][4], roundkeys[11][4][4];
    unsigned int x;

    printf("Nhap Plaintext (16 byte hex, cach nhau boi dau cach): ");
    for (int i = 0; i < 16; i++) {
        scanf("%02x", &x);     // nhap hex tu ban phim, luu vao bien x, viet lien khong co 0x truoc so hex
        input[i] = (uint8_t)(x);
    }

    printf("Nhap Key (16 byte hex, cach nhau boi dau cach): ");
    for (int i = 0; i < 16; i++) {
        scanf("%02x", &x);
        key[i] = (uint8_t)(x);
    }

    input_to_matrix(state, input);
    key_expansion(key, roundkeys);
    addRoundkey(state, roundkeys[0]);

    for (int round = 1; round <= 10; round++) {
        subBytes(state);
        ShiftRows(state);
        if (round != 10) 
            MixColumns(state);
        addRoundkey(state, roundkeys[round]);
    }

    matrix_to_output(output, state);

    printf("Ciphertext: ");
    for (int i = 0; i < 16; i++) {
        printf("0x%02x ", output[i]);
    }
    printf("\n");

    return 0;
}