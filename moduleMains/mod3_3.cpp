//
// Created by elder on 12/29/2026.
//

#include "../include/byte_utils.h"
#include "../include/virtual_uart.h"
#include "../include/packet.h"
#include "../include/ring_buffer.h"

int main() {
    Packet five_byte_packet;
    Packet twenty_byte_packet;

    five_byte_packet.start = 0xAA;
    five_byte_packet.message_type = 0x01;
    five_byte_packet.payload_length = 0x01;
    five_byte_packet.payload_bytes[0] = 0x01;
    five_byte_packet.checksum_value = 0x10;

    twenty_byte_packet.start = 0xAA;
    twenty_byte_packet.message_type = 0x02;
    twenty_byte_packet.payload_length = 16;
    for (int i = 0; i < twenty_byte_packet.payload_length; i++) {
        twenty_byte_packet.payload_bytes[i] = 0x01 + (uint8_t)i;
    }
    twenty_byte_packet.checksum_value = 0x65;

    auto one_byte_packet_time = time_per_byte(115200);
    auto five_byte_packet_time = time_per_packet(115200, five_byte_packet);
    auto twenty_byte_packet_time = time_per_packet(115200, twenty_byte_packet);

    std:: cout << one_byte_packet_time << std:: endl;
    std:: cout << five_byte_packet_time << std:: endl;
    std:: cout << twenty_byte_packet_time << std:: endl;
    std:: cout << std:: endl;

    RingBuffer buffer;
    uint8_t return_byte = 0x00;

    if (buffer.pop(return_byte)) {
        std:: cout << (int)return_byte << std:: endl;
    } else {
        std:: cout << "Buffer is empty" << std:: endl;
    }

    buffer.push(0x01);
    buffer.push(0x02);
    buffer.push(0x03);
    buffer.push(0x04);
    buffer.push(0x05);
    buffer.push(0x06);
    buffer.push(0x07);
    buffer.push(0x08);
    if (!buffer.push(0x09)) {
        std:: cout << "Buffer is full" << std:: endl;
    }

    if (buffer.pop(return_byte)) {
        std:: cout << (int)return_byte << std:: endl;
    } else {
        std:: cout << "Buffer is empty" << std:: endl;
    }
    if (!buffer.push(0x09)) {
        std:: cout << "Buffer is full" << std:: endl;
    }

    std:: cout << "Is buffer empty: " << (buffer.is_empty() ? "True" : "False") << std:: endl;
    std:: cout << "Is buffer full: " << (buffer.is_full() ? "True" : "False") << std:: endl;
    std:: cout << "Peeked value: " << (int)buffer.peek(return_byte) << std:: endl;

    return 0;
}
