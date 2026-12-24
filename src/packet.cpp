//
// Created by elder on 12/24/2026.
//

#include "../include/packet.h"

packet_t::packet_t() {
    start = 0x00;
    message_type = 0x00;
    payload_length = 0x00;
    payload_bytes.reserve(16);
}

std::vector<int16_t> serialization(packet_t &packet) {
    if (packet.start != 0xAA) {
        std:: cerr << "Invalid start byte" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (packet.message_type < 0x01 || packet.message_type > 0x05) {
        std:: cerr << "Message byte is too small or too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (packet.payload_length <= 0x00 || packet.payload_length > 0x10) {
        std:: cerr << "Payload length is too small or too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    auto packet_length = 3 + packet.payload_bytes.size();

    std::vector<int16_t> serialized;
    serialized.reserve(packet_length);

    serialized.emplace_back(packet.start);
    serialized.emplace_back(packet.message_type);
    serialized.emplace_back(packet.payload_length);
    for (auto &byte : packet.payload_bytes) {
        serialized.emplace_back(byte);
    }

    return serialized;
}
