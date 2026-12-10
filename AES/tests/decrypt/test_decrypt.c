#include "aes128.h"
#include <stdio.h>

int main(void) {
    uint8_t input[16] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x11
    };
    uint8_t key[16] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    
    uint8_t output[16];
    uint8_t output_inv[16];

    encrypt(input, key, output);
    decrypt(output, key, output_inv);

    for (int i = 0; i < 16; i++) {
        if (output_inv[i] != input[i]) {
            printf("FAIL tai byte %d: output_inv=0x%02x, input=0x%02x\n", i, output_inv[i], input[i]);
            return 1;
        }
    }

    printf("test_decrypt : PASSED\n");
    return 0;
}