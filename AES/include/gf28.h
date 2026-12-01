#pragma once
#include <cstdint>
#include <string>

unsigned int string_to_bit(std::string bit_string);

std::string NumToBinary(uint8_t num, int num_bits = 8);

unsigned int multiple_mod_single(std::string coeff);

unsigned int multiple_mod_result(std::string coeff_fx, std::string coeff_gx);

uint8_t inverse(uint8_t x);

uint8_t multiple(uint8_t a, uint8_t b);

