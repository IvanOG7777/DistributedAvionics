//
// Created by elder on 12/24/2026.
//

#include <iostream>
#include "../include/packet.h"

int main() {
    packet_t packet;
    packet.start = 0xAA;
    packet.message_type = 0x01;
    packet.payload_length = 0x03;
    packet.payload_bytes.emplace_back(0x50);
    packet.payload_bytes.emplace_back(0x40);
    packet.payload_bytes.emplace_back(0x30);

    print_packet(packet);

    auto serialized = serialization(packet);

    for (auto &byte : serialized) {
        std:: cout << byte << " ";
    }
    std:: cout << std:: endl;

    auto new_packet = deserialization(serialized);

    print_packet(new_packet);

    return 0;
}