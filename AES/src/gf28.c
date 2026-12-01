#include "gf28.h"
#include "my_string.h"

const int num_bits = 8;  // số bit của GF(2^8)
const char *heso_dathuctoigian = "100011011";  // m(x) = x^8 + x^4 + x^3 + x + 1

unsigned int string_to_bit(char *bit_string) {
    unsigned int value_bit = 0;
    for (int i = 0; i < my_strlen(bit_string); i++) {
        value_bit = ( value_bit << 1) | (bit_string[i] - '0');
    }
    return value_bit;
}

char *NumToBinary(uint8_t num, char result[num_bits + 1], int num_bits) {
    // null ở cuối nên out[9]
    result[num_bits + 1] = '\0';
    int idx = 0;
    for (int i = num_bits - 1; i >= 0; i--) {
        result[idx++] = ((num >> i) & 1) ? '1' : '0';
    }
    return result;
}

unsigned int multiple_mod_single(char *coeff) {       // x.g(x) mod m(x)
    uint8_t value1 = 0x1B;  // he so da thuc sau dich: 00011011
    uint8_t value2 = (uint8_t)string_to_bit(coeff); 
    int highest_bit = (value2 & 0x80) != 0;           // kiem tra bit dau tien cua da thuc sau khi nhan 
    value2 <<= 1;
    if (highest_bit) {
        value2 ^= value1;
    }
    return value2;
}

unsigned int multiple_mod_result(char *coeff_fx, char *coeff_gx) {   // cong cac phan tu sau khi mod
    unsigned int final_result = 0;
    char coeff_gx_temp[num_bits + 1];
    for (int i = my_strlen(coeff_fx) - 1; i >= 0; i--) {
        if (coeff_fx[i] == '1') {                        // co 1 thi cong
            final_result ^= string_to_bit(coeff_gx);
        }
        unsigned int tmp = multiple_mod_single(coeff_gx);
        coeff_gx = NumToBinary(tmp, coeff_gx_temp, num_bits);   
    }
    return final_result;
}

uint8_t inverse(uint8_t x) {
    if (x == 0) {
        return 0; // QUY UOC CUA AES128
    }
    char coeff_x_temp[num_bits + 1];
    char *coeff_x = NumToBinary(x, coeff_x_temp, num_bits);  // chuyển dạng đa thức
    for (int i = 1; i < (1 << num_bits); i++) { 
        char coeff_i_tmp[num_bits + 1];
        char *coeff_i = NumToBinary(i, coeff_i_tmp, num_bits);
        if (multiple_mod_result(coeff_x, coeff_i) == 1) {   // neu bang 1 thi i la nghich dao cua x
            return (uint8_t)i;
        }
    }
    return 0; 
}

uint8_t multiple(uint8_t a, uint8_t b) {
    char coeff_a[num_bits + 1], coeff_b[num_bits + 1];
    char *coeff_a_result = NumToBinary(a, coeff_a, num_bits);
    char *coeff_b_result = NumToBinary(b, coeff_b, num_bits);
    unsigned int result = multiple_mod_result(coeff_a_result, coeff_b_result);
    return (uint8_t)result;
}
