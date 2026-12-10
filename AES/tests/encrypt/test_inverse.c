#include "gf28.h"
#include <stdio.h>

int main() {
    // ví dụ theo bài trên lớp
    printf("Nghich dao cua 0x11 la: 0x%x\n", inverse(0x11));    
    
    if (inverse(0x00) != 0x00 || inverse(0x01) != 0x01) {
        printf("FAIL: sai truong hop bien 0x00 / 0x01\n");
        return 1;
    }
    for (int x = 1; x < 256; x++) {
        uint8_t inv = inverse((uint8_t)x);
        uint8_t product = multiple((uint8_t)x, inv);
        printf("x = 0x%02x, inv = 0x%02x, product = 0x%02x\n", x, inv, product);
        if (product != 0x01) {
            printf("FAIL tai x = 0x%02x (inv = 0x%02x, product = 0x%02x)\n", x, inv, product);
            return 1;
        }
    }
    printf("test_inverse: ALL PASSED (256 phần tử)\n");
    return 0;
}