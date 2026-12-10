#include "aes128.h"
#include "gf28.h"
#include <stdio.h>

void input_to_matrix
(uint8_t matrix[4][4], uint8_t input[16]) { // chuyen input 16 byte sang ma tran 4x4
    for (int cols = 0; cols  < 4; cols ++) {
        for (int rows = 0; rows < 4; rows++) {
            matrix[rows][cols] = input[cols * 4 + rows];
        }
    }
}

void matrix_to_output
(uint8_t output[16], uint8_t matrix[4][4]) { // chuyen ma tran 4x4 sang output 16 byte
    for (int cols = 0; cols < 4; cols++) {
        for (int rows = 0; rows < 4; rows++) {
            output[cols * 4 + rows] = matrix[rows][cols];
        }
    }
}   

void print_matrix
(uint8_t matrix[4][4]) { // in ma tran 4x4 theo hexa16
    for (int rows = 0; rows < 4; rows++) {
        for (int cols = 0; cols < 4; cols++) {
            printf("0x%02x ", matrix[rows][cols]);
        }
        printf("\n");
    }
}

void addRoundkey
(uint8_t matrix[4][4], uint8_t roundkey[4][4]) { // XOR ma tran input voi roundkey 128 bit
    for (int cols = 0; cols < 4; cols++) {
        for (int rows = 0; rows < 4; rows++) {
            matrix[rows][cols] ^= roundkey[rows][cols];
        }
    }
}

uint8_t sbox(uint8_t a) {
    uint8_t b = inverse(a);

    int b_bits[8];
    int c[8] = {1, 1, 0, 0, 0, 1, 1, 0}; // vector c
    int y[8] = {0};
    
    // chuyen b sang dang bit array
    int temp = b;
    for (int i = 0; i < 8; i++) {
        b_bits[i] = temp & 1;
        temp >>= 1;
    }
    
    // dung cong thuc y = A.x^-1 + c
    for (int i = 0; i < 8; i++) {
        y[i] = b_bits[i] 
            ^ b_bits[(i + 4) % 8] 
            ^ b_bits[(i + 5) % 8] 
            ^ b_bits[(i + 6) % 8] 
            ^ b_bits[(i + 7) % 8] 
            ^ c[i];
    }
    
    // ghep cac bit y_array lai thanh 1 byte uint8_t
    uint8_t result = 0;
    for (int i = 0; i < 8; i++) {
        result = result | (y[i] << i);
    }
    return (uint8_t)(result);
}

uint8_t inv_sbox(uint8_t a) {
    int c[8] = {1, 1, 0, 0, 0, 1, 1, 0}; // vector c
    int y_bits[8];
    int b_bits[8] = {0};

    // chuyen a sang dang bit array
    int temp = a;
    for (int i = 0; i < 8; i++) {
        y_bits[i] = temp & 1;
        temp >>= 1;
        y_bits[i] ^= c[i]; // phép XOR với vector c để lấy y + c
    }

    // dung cong thuc x^-1 = A^-1.(y + c)
    for (int i = 0; i < 8; i++) {
        b_bits[i] = y_bits[(i + 2) % 8] 
            ^ y_bits[(i + 5) % 8] 
            ^ y_bits[(i + 7) % 8]; 
    }

    // ghep cac bit b_array lai thanh 1 byte uint8_t
    uint8_t result = 0;
    for (int i = 0; i < 8; i++) {
        result = result | (b_bits[i] << i);
    }
    
    return inverse(result);
}

void subBytes(uint8_t input[4][4]) {
    for (int cols = 0; cols < 4; cols++)
    {
        for (int rows = 0; rows < 4; rows++)
        {
            input[rows][cols] = sbox(input[rows][cols]);
        }
    }
}

void inv_subBytes(uint8_t state[4][4]) {
    for (int cols = 0; cols < 4; cols++) {
        for (int rows = 0; rows < 4; rows++) {
            state[rows][cols] = inv_sbox(state[rows][cols]);
        }
    }
}

void ShiftRows(uint8_t state[4][4])
{
    uint8_t temp[4][4];
    for (int rows = 0; rows < 4; rows++) {
        for (int cols = 0; cols < 4; cols++) {
            temp[rows][cols] = state[rows][(cols + rows) % 4];  // shift left theo hang
        }
    }
    for (int rows = 0; rows < 4; rows++) {
        for (int cols = 0; cols < 4; cols++) {
            state[rows][cols] = temp[rows][cols];
        }
    }
}

void inv_ShiftRows(uint8_t state[4][4]) {
    uint8_t temp[4][4];
    for (int rows = 0; rows < 4; rows++) {
        for (int cols = 0; cols < 4; cols++) {
            temp[rows][cols] = state[rows][(cols - rows + 4) % 4]; // shift right theo hang
        }
    }
    for (int rows = 0; rows < 4; rows++) {
        for (int cols = 0; cols < 4; cols++) {
            state[rows][cols] = temp[rows][cols];
        }
    }
}

void MixColumns(uint8_t state[4][4]) {
    uint8_t temp[4][4];
    for (int cols = 0; cols < 4; cols++) {
        temp[0][cols] = multiple(0x02, state[0][cols])
            ^ multiple(0x03, state[1][cols])
            ^ state[2][cols]
            ^ state[3][cols];
        temp[1][cols] = state[0][cols]
            ^ multiple(0x02, state[1][cols])
            ^ multiple(0x03, state[2][cols])
            ^ state[3][cols];
        temp[2][cols] = state[0][cols]
            ^ state[1][cols]
            ^ multiple(0x02, state[2][cols])
            ^ multiple(0x03, state[3][cols]);
        temp[3][cols] = multiple(0x03, state[0][cols])
            ^ state[1][cols]
            ^ state[2][cols]
            ^ multiple(0x02, state[3][cols]);
    }
    for (int cols = 0; cols < 4; cols++) {
        for (int rows = 0; rows < 4; rows++) {
            state[rows][cols] = temp[rows][cols];
        }
    }
}

void inv_MixColumns(uint8_t state[4][4]) {
    uint8_t temp[4][4];
    for (int cols = 0; cols < 4; cols++) {
        temp[0][cols] = multiple(0x0e, state[0][cols])
            ^ multiple(0x0b, state[1][cols])
            ^ multiple(0x0d, state[2][cols])
            ^ multiple(0x09, state[3][cols]);
        temp[1][cols] = multiple(0x09, state[0][cols])
            ^ multiple(0x0e, state[1][cols])
            ^ multiple(0x0b, state[2][cols])
            ^ multiple(0x0d, state[3][cols]);
        temp[2][cols] = multiple(0x0d, state[0][cols])
            ^ multiple(0x09, state[1][cols])
            ^ multiple(0x0e, state[2][cols])
            ^ multiple(0x0b, state[3][cols]);
        temp[3][cols] = multiple(0x0b, state[0][cols])
            ^ multiple(0x0d, state[1][cols])
            ^ multiple(0x09, state[2][cols])
            ^ multiple(0x0e, state[3][cols]);
    }
    for (int cols = 0; cols < 4; cols++) {
        for (int rows = 0; rows < 4; rows++) {
            state[rows][cols] = temp[rows][cols];
        }
    }
}

void key_expansion(uint8_t key[16], uint8_t subkeys[11][4][4]) {  // Sinh khóa con subkey
    const uint8_t rcon[10] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1B, 0x36};
    
    // Chuyển khóa chính sang ma trận 4x4
    input_to_matrix(subkeys[0], key);

    for (int round = 1; round <= 10; round++) {
        uint8_t temp[4] = {0};

        // Lấy cột cuối cùng của subkey trước đó và xoay trái 1 byte
        for (int i = 0; i < 4; i++) {
            temp[i] = subkeys[round-1][(i + 1) % 4][3]; // dịch vòng trái 1 byte
        }
        for (int i = 0; i < 4; i++) {
            temp[i] = sbox(temp[i]); // Thay thế bằng S-box
        }   
        temp[0] ^= rcon[round - 1]; // XOR word[0] với Rcon = g(w)
        
        // XOR với cột đầu tiên của subkey trước đó: w[i] = w[i-4] xor g(w[i-1])
        for (int rows = 0; rows < 4; rows++) {
            subkeys[round][rows][0] = subkeys[round - 1][rows][0] ^ temp[rows];
        }

        // Các cột còn lại: w[i] = w[i-4] xor w[i-1]
        for (int cols = 1; cols < 4; cols ++) {
            for (int rows = 0; rows < 4; rows++) {
                subkeys[round][rows][cols] = subkeys[round -1][rows][cols] ^ subkeys[round][rows][cols - 1];
            }
        }
    }
}

void encrypt(uint8_t plaintext[16], uint8_t key[16], uint8_t ciphertext[16]) {
    uint8_t state[4][4];
    uint8_t roundkeys[11][4][4];

    input_to_matrix(state, plaintext);
    key_expansion(key, roundkeys);
    addRoundkey(state, roundkeys[0]);

    for (int round = 1; round <= 10; round++) {
        subBytes(state);
        ShiftRows(state);

        // Vòng cuối không có MixColumns
        if (round != 10) {
            MixColumns(state);
        }
        addRoundkey(state, roundkeys[round]);
    }
    matrix_to_output(ciphertext, state);
}

void decrypt(uint8_t ciphertext[16], uint8_t key[16], uint8_t plaintext[16]) {
    uint8_t state[4][4];
    uint8_t roundkeys[11][4][4];

    input_to_matrix(state, ciphertext);
    key_expansion(key, roundkeys);
    addRoundkey(state, roundkeys[10]);

    for (int round = 9; round >= 0; round--) {
        inv_ShiftRows(state);
        inv_subBytes(state);
        addRoundkey(state, roundkeys[round]);

        // Vòng cuối không có inv_MixColumns
        if (round != 0) {
            inv_MixColumns(state);
        }
    }
    matrix_to_output(plaintext, state);
}