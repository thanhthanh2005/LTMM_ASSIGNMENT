#include "aes128.h"
#include <stdio.h>

int main() {

    // ví dụ trên lớp

    uint8_t state[4][4] = {
        {0x63, 0x63, 0x63, 0x63},
        {0x63, 0x63, 0x63, 0x63},
        {0x63, 0x63, 0x63, 0x82},
        {0x63, 0x63, 0x63, 0x82},
    };
    
    uint8_t expected_state[4][4] = {
        {0x63, 0x63, 0x63, 0x63},
        {0x63, 0x63, 0x63, 0x63},
        {0x63, 0x82, 0x63, 0x63},
        {0x82, 0x63, 0x63, 0x63},
    };

    printf("Ma tran truoc khi ShiftRows:\n");
    print_matrix(state);

    printf("Ma tran sau khi ShiftRows:\n");
    ShiftRows(state);
    
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            if (state[r][c] != expected_state[r][c]) {
                printf("Lỗi tại vị trí (%d, %d): ", r, c);
                printf("Kết quả: %02x, Kỳ vọng: %02x\n", state[r][c], expected_state[r][c]);
            }
        }
    }
    print_matrix(state);

    return 0;
}