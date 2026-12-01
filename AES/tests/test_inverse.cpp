#include "gf28.h"
#include <iostream>
#include <cassert>

int main() {
    // ví dụ theo bài trên lớp
    std::cout << "Nghich dao cua 0x11 la: 0x" 
    << std::hex << (int)inverse(0x11) << std::endl;
    
    assert(inverse(0x00) == 0x00);
    assert(inverse(0x01) == 0x01);
    
    // test nghịch đảo các phần tử trong GF(2^8)
    for (int x = 1; x < 256; x++) {
        uint8_t inv = inverse(static_cast<uint8_t>(x));
        uint8_t product = multiple(static_cast<uint8_t>(x), inv);
        assert(product == 0x01);
    }
}