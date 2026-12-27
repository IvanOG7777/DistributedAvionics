//
// Created by elder on 12/26/2026.
//

#include "../include/byte_utils.h"

std::vector<uint8_t> big_endian_2(uint16_t passed_byte) {
    std:: vector<uint8_t> bytes;
    bytes.reserve(2);

    uint8_t upper_byte = passed_byte >> 8;
    uint8_t lower_byte = passed_byte & 0x00FF;

    bytes.emplace_back(upper_byte);
    bytes.emplace_back(lower_byte);

    return bytes;
}

uint16_t decode_to_uint16(std:: vector<uint8_t> bytes) {
    if (bytes.size() != 2) {
        return 0x0000;
    }

    auto result = 0x0000;
    result |= bytes[0];
    result = result << 8;
    result |= bytes[1];

    return result;
}

std:: vector<uint8_t>big_endian_4(uint32_t passed_byte) {
    std:: vector<uint8_t> bytes;
    bytes.reserve(4);

    for (int i = 0; i < 4; i++) {
        uint8_t byte = 0x00;
        byte = passed_byte & 0xFF000000;
        passed_byte = passed_byte << 8;
        bytes.emplace_back(byte);
    }

    return bytes;
}
uint32_t decode_to_uint32(std:: vector<uint8_t> bytes);
