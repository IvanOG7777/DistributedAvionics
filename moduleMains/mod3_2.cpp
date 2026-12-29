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
    auto u32_result = decode_to_uint32(vector32_result);

    std:: vector<uint8_t> bytes1 = {0x01, 0x02, 0xFF, 0xFF};
    auto checksum_add = checksum_additive(bytes1);
    auto checksum_XORed = checksum_XOR(bytes1);

    for (auto &byte : vector16_result) {
        std:: cout << (int)byte << " ";
    }
    std:: cout << std:: endl;
    std:: cout << "Reconstructed: " << (int)u16_result << std:: endl;
    for (auto &byte : vector32_result) {
        std:: cout << (int)byte << " ";
    }
    std:: cout << std:: endl;

    std:: cout << "Reconstructed: " << (long long)u32_result << std:: endl;

    std:: cout << "Checksum: " << (int)checksum_add << std:: endl;
    std:: cout << "Checksum: " << (int)checksum_XORed << std:: endl;


    std:: vector<uint8_t> values;
    values.emplace_back(0xAA);
    values.emplace_back(0x01);
    values.emplace_back(0x02);
    values.emplace_back(0x50);
    values.emplace_back(0x40);
    auto crc_value = crc_8(values);
    std:: cout << "Final crc value with 0x01 is: " << (int)crc_value << std:: endl;
    return 0;
}