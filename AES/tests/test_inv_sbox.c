#include "aes128.h"
#include <stdio.h>

int main (void) {
    printf("sbox(0x00) = 0x%02x, inv_sbox(0x63) = 0x%02x\n", sbox(0x00), inv_sbox(0x63));
    printf("sbox(0x11) = 0x%02x, inv_sbox(0x82) = 0x%02x\n", sbox(0x11), inv_sbox(0x82));

    for (int i = 0; i < 256; i++) {
        uint8_t x = sbox(i);
        uint8_t y = inv_sbox(x);
        if (y != i) {
            printf("FAIL tai x = 0x%02x: sbox = 0x%02x, inv_sbox = 0x%02x\n", x, sbox(x), y);
            return 1;
        }
    }
    printf("All tests passed!\n");
    return 0;
}