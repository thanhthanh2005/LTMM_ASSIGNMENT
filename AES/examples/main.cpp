#include "aes128.h"
#include <iostream>

int main() {
    uint8_t input[16], key[16], output[16];
    uint8_t state[4][4], roundkeys[11][4][4];
    int x;

    std::cout << "Nhap Plaintext (16 byte hex, cach nhau boi dau cach): ";
    for (int i = 0; i < 16; i++) {
        std::cin >> std::hex >> x;
        input[i] = static_cast<uint8_t>(x);
    }

    std::cout << "Nhap Key (16 byte hex, cach nhau boi dau cach): ";
    for (int i = 0; i < 16; i++) {
        std::cin >> std::hex >> x;
        key[i] = static_cast<uint8_t>(x);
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

    std::cout << "Ciphertext: ";
    for (int i = 0; i < 16; i++) {
        std::cout << std::hex << (int)output[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}