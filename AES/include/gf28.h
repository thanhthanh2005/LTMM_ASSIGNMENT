#ifndef GF28_H
#define GF28_H
typedef unsigned char uint8_t;

unsigned int string_to_bit(char *bit_string);

char *NumToBinary(uint8_t num, char result[9], int num_bits);

unsigned int multiple_mod_single(char *coeff);

unsigned int multiple_mod_result(char *coeff_fx, char *coeff_gx);

uint8_t inverse(uint8_t x);

uint8_t multiple(uint8_t a, uint8_t b);

#endif