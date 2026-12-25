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
    packet.payload_bytes[0] = (0x50);
    packet.payload_bytes[1] = (0x40);
    packet.payload_bytes[2] = (0x30);

    print_packet(packet);

    auto serialized = serialization(packet);

    auto new_packet = deserialization(serialized);
    std:: cout << std:: endl;

    print_packet(new_packet);
    std:: cout << std:: endl;

    packet_t p;
    std:: vector<uint8_t> bytes;

    uint8_t start = 0xAA;
    uint8_t message = 0x02;
    uint8_t length = 0x00;
    uint8_t payload1 = 0x55;

    bytes.emplace_back(start);
    bytes.emplace_back(message);
    bytes.emplace_back(length);
    bytes.emplace_back(payload1);

    for (auto &byte : bytes) {
        auto packet_result = stream_packet(byte, p);
        std:: cout << "Packet state: " << packet_result.state << std:: endl;
        std:: cout << "Packet FSM state: " << packet_result.fsm_state << std:: endl;
        std:: cout << "Packet start: " << (int)p.start << std:: endl;
        std:: cout << "Packet message: " << (int)p.message_type << std:: endl;
        std:: cout << "Packet length: " << (int)p.payload_length << std:: endl;
        std:: cout << "Packet payload: ";
        for (int i = 0; i < p.payload_length; i++) {
            std:: cout << (int)p.payload_bytes[i] << " ";
        }
        std:: cout << std:: endl;
        std:: cout << std:: endl;
    }

    return 0;
}