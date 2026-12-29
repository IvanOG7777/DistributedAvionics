//
// Created by elder on 12/26/2026.
//

#include <iostream>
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

uint16_t decode_to_uint16(std:: vector<uint8_t> const &bytes) {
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
    bytes.resize(4);

    int place_index = 3;
    uint32_t copied_byte = passed_byte;
    for (int i = 0; i < 4; i++) {
        uint8_t byte = 0x00;
        byte = copied_byte & 0X000000FF;
        copied_byte = copied_byte >> 8;
        bytes[place_index] = (byte);
        place_index--;
    }

    return bytes;
}
uint32_t decode_to_uint32(std:: vector<uint8_t> const &bytes) {
    if (bytes.size() != 4) {
        return 0x00000000;
    }

    uint32_t result = 0x00000000;

    for (int i = 0; i < 3; i++) {
        result |= bytes[i];
        result = result << 8;
    }

    result |= bytes[3];

    return result;
}

uint8_t checksum_additive(std::vector<uint8_t> const &bytes) {
    uint8_t result = 0x00;
    for (int i = 0; i < bytes.size(); i++) {
        result += bytes[i];
    }

    return result;
}

uint8_t checksum_XOR(std::vector<uint8_t> const &bytes) {
    uint8_t result = 0x00;

    for (int i = 0; i < bytes.size(); i++) {
        result ^= bytes[i];
    }

    return result;
}

uint8_t crc_8(std:: vector<uint8_t> const &bytes) {
    uint8_t polynomial = 0x07;
    uint8_t result = 0x00;

    for (size_t i = 1; i < bytes.size();  i++) {
        result ^= bytes[i];

        for (int j = 0; j < 8; j++) {
            if ((result & 0x80) == 0x80) {
                result = result << 1;
                result ^= polynomial;
                std:: cout << "Result: " << (int)result << std:: endl;
                continue;
            }

            result = result << 1;
            std:: cout << "Result: " << (int)result << std:: endl;
        }
    }

    return result;
}
