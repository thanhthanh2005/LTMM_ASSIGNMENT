#include "aes128.h"
#include <stdio.h>

int main() {
    uint8_t input[16], key[16], output[16];
    uint8_t output_inv[16];
    unsigned int x;

    printf("Nhap Plaintext (16 byte hex, cach nhau boi dau cach): ");
    for (int i = 0; i < 16; i++) {
        scanf("%02x", &x);     // nhap hex tu ban phim, luu vao bien x, viet lien khong co 0x truoc so hex
        input[i] = (uint8_t)(x);
    }

    printf("\nNhap Key (16 byte hex, cach nhau boi dau cach): ");
    for (int i = 0; i < 16; i++) {
        scanf("%02x", &x);
        key[i] = (uint8_t)(x);
    }

    encrypt(input, key, output);

    printf("\nCiphertext: ");
    for (int i = 0; i < 16; i++) {
        printf("0x%02x ", output[i]);
    }
    
    decrypt(output, key, output_inv);
    printf("\nPlaintext_decrypt: ");
    for (int i = 0; i < 16; i++) {
        printf("0x%02x ", output_inv[i]);
    }
    printf("\n");
    return 0;
}