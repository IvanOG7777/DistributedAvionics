//
// Created by elder on 12/26/2026.
//

#ifndef DISTRIBUTEDAVIONICS_BYTE_UTILS_H
#define DISTRIBUTEDAVIONICS_BYTE_UTILS_H

#include <cstdint>
#include <vector>

std:: vector<uint8_t>big_endian_2(uint16_t passed_byte);
uint16_t decode_to_uint16(std:: vector<uint8_t> const &bytes);

std:: vector<uint8_t>big_endian_4(uint32_t passed_byte);
uint32_t decode_to_uint32(std:: vector<uint8_t> const &bytes);

uint8_t checksum_additive(std::vector<uint8_t> const &bytes);
uint8_t checksum_XOR(std::vector<uint8_t> const &bytes);

uint8_t crc_8(std:: vector<uint8_t> const &bytes);

#endif //DISTRIBUTEDAVIONICS_BYTE_UTILS_H