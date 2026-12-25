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

    packet_t p;
    uint8_t start = 0xAA;
    uint8_t message = 0x02;
    uint8_t length = 0x0FF;
    uint8_t payload1 = 0x55;
    stream_packet(start, p);
    stream_packet(message, p);
    stream_packet(length, p);
    stream_packet(payload1, p);

    return 0;
}