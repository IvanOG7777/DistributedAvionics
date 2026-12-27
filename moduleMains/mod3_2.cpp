//
// Created by elder on 12/26/2026.
//

#include <iostream>
#include "../include/byte_utils.h"
#include "../include/checksum.h"

int main() {
    auto vector16_result = big_endian_2(0x1234);
    auto u16_result = decode_to_uint16(vector16_result);
    auto vector32_result = big_endian_4(0x12345678);

    for (auto &byte : vector16_result) {
        std:: cout << (int)byte << " ";
    }
    std:: cout << std:: endl;
    std:: cout << "Reconstructed: " << (int)u16_result << std:: endl;
    for (auto &byte : vector32_result) {
        std:: cout << (int)byte << " ";
    }
    return 0;
}