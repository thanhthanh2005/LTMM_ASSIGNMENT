#include "aes128.h"
#include <stdio.h>

int main(void) {
    uint8_t input[4][4] = {
        {0x00, 0x11, 0x22, 0x33},
        {0x44, 0x55, 0x66, 0x77},
        {0x88, 0x99, 0xaa, 0xbb},
        {0xcc, 0xdd, 0xee, 0xff}
    };
    uint8_t state[4][4];

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            state[r][c] = input[r][c];
        }
    }

    printf("Ma tran ban dau:\n");
    print_matrix(state);

    ShiftRows(state);
    printf("Ma tran sau ShiftRows:\n");
    print_matrix(state);

    inv_ShiftRows(state);
    printf("Ma tran sau inv_ShiftRows:\n");
    print_matrix(state);

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (state[r][c] != input[r][c]) {
                printf("FAIL tai [%d][%d]\n", r, c);
                return 1;
            }
        }
    }

    printf("test_inv_shiftrows: PASSED\n");
    return 0;
}