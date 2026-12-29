//
// Created by elder on 12/24/2026.
//

#include <iostream>
#include "../include/packet.h"

int main() {

    Packet packet;
    packet.start = 0xAA;
    packet.message_type = 0x05;
    packet.payload_length = 0x00;
    // packet.payload_bytes[0] = 0x55;

    auto result = serialization(packet);
    for (auto byte : result) {
        std:: cout << (int)byte << " ";
    }
    std:: cout << std:: endl;

    std:: vector<uint8_t> bytes;


    uint8_t byte1 = 0xAA;
    uint8_t byte2 = 0x03;
    uint8_t byte3 = 0x01;
    uint8_t byte4 = 0x055;

    uint8_t byte5 = 0x04;
    uint8_t byte6 = 0xAA;
    uint8_t byte7 = 0x05;
    uint8_t byte8 = 0x00;
    uint8_t byte9 = 0x41;
    // uint8_t checksum2 = 0x38;


    bytes.emplace_back(byte1);
    bytes.emplace_back(byte2);
    bytes.emplace_back(byte3);
    bytes.emplace_back(byte4);
    bytes.emplace_back(byte5);
    bytes.emplace_back(byte6);
    bytes.emplace_back(byte7);
    bytes.emplace_back(byte8);
    bytes.emplace_back(byte9);

    for (auto &byte : bytes) {
        auto packet_result = stream_packet(byte, packet);
        std:: cout << "Packet FSM state: " << packet_result.fsm_state << std:: endl;
        std:: cout << "Packet start: " << (int)packet.start << std:: endl;
        std:: cout << "Packet message: " << (int)packet.message_type << std:: endl;
        std:: cout << "Packet length: " << (int)packet.payload_length << std:: endl;
        std:: cout << "Packet payload: ";
        for (int i = 0; i < packet.payload_length; i++) {
            std:: cout << (int)packet.payload_bytes[i] << " ";
        }
        std:: cout << std:: endl;
        std:: cout << std:: endl;

        if (packet_result.fsm_state == COMPLETE) {
            std:: cout << "Packet complete" << std:: endl;
        }

        if (packet_result.fsm_state == INVALID) {
            std:: cout << "Error packet state: " << packet.state << std:: endl;
            std:: cout << "Error byte is: " << (int)byte << std:: endl;
            std:: cout << std:: endl;
        }
        std:: cout << std:: endl;
    }

    return 0;
}