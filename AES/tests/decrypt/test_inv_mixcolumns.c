#include "aes128.h"
#include <stdio.h>

int main(void) {
    uint8_t input[4][4] = {
        {0xd4, 0xe0, 0xb8, 0x1e},
        {0xbf, 0xb4, 0x41, 0x27},
        {0x5d, 0x52, 0x11, 0x98},
        {0x30, 0xae, 0xf1, 0xe5}
    };
    uint8_t state[4][4];

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            state[r][c] = input[r][c];
        }
    }

    printf("Ma tran ban dau:\n");
    print_matrix(state);

    MixColumns(state);
    printf("Ma tran sau MixColumns:\n");
    print_matrix(state);

    inv_MixColumns(state);
    printf("Ma tran sau inv_MixColumns:\n");
    print_matrix(state);

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (state[r][c] != input[r][c]) {
                printf("FAIL tai [%d][%d]\n", r, c);
                return 1;
            }
        }
    }

    printf("test_inv_MixColumns: PASSED\n");
    return 0;
}