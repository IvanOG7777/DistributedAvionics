//
// Created by elder on 12/24/2026.
//

#include "../include/packet.h"

#include <cassert>

packet_t::packet_t() {
    start = 0xAA;
    message_type = 0x00;
    payload_length = 0x00;
    payload_bytes = static_cast<int8_t *>(calloc(16, sizeof(int8_t)));
}

packet_t::~packet_t() {
    free(payload_bytes);
    payload_bytes = nullptr;
}

std::vector<int8_t> serialization(packet_t &packet) {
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

    std::vector<int8_t> serialized;
    serialized.reserve(packet.payload_length);

    serialized.emplace_back(packet.start);
    serialized.emplace_back(packet.message_type);
    serialized.emplace_back(packet.payload_length);\
    for (int i = 0; i < packet.payload_length; i++) {
        serialized.emplace_back(packet.payload_bytes[i]);
    }

    return serialized;
}

packet_t &deserialization(std::vector<int8_t> &serialized) {
    if (serialized[0] != 0xAA) {
        std:: cerr << "Serialized starting byte isn't 0xAA" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (serialized[1] < 0x01 || serialized[1] > 0x05) {
        std:: cerr << "Serialized message byte byte is too small or too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (serialized[2] < 0x00 || serialized[2] > 0x10) {
        std:: cerr << "Payload length byte is too small or too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (serialized.size() - 3 != serialized[2] || serialized.size() - 3 == 0) {
        std:: cerr << "Wrong amount of payload bytes" << std:: endl;
        exit(EXIT_FAILURE);
    }

    packet_t reconstructed;
    reconstructed.start = serialized[0];
    reconstructed.message_type = serialized[1];
    reconstructed.payload_length = serialized[2];
    int
    for (size_t i = 3; i < serialized.size(); i++) {
        reconstructed.payload_bytes.emplace_back(serialized[i]);
    }

    return reconstructed;
}

void print_packet(packet_t &packet) {
    std:: cout << "Start byte: " << packet.start << std:: endl;
    std:: cout << "Message byte: " << packet.message_type << std::endl;
    std:: cout << "Payload length: " << packet.payload_length << std:: endl;
    std:: cout << "Payload bytes: ";

    for (int i = 0; i < packet.payload_length; i++) {
        std:: cout << packet.payload_bytes[i] << " ";
    }
    std:: cout << std:: endl;
}
