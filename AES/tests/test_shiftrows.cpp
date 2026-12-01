#include "aes128.h"
#include <cassert>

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

    std::cout << "Ma tran truoc khi ShiftRows:" << std::endl;
    print_matrix(state);

    std::cout << "Ma tran sau khi ShiftRows:" << std::endl;
    ShiftRows(state);
    
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            assert(state[r][c] == expected_state[r][c]);
        }
    }
    print_matrix(state);

    return 0;
}