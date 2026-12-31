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
    // auto twenty_byte_packet_time = time_per_packet(10000, twenty_byte_packet);

    std:: cout << one_byte_packet_time << std:: endl;
    std:: cout << five_byte_packet_time << std:: endl;
    std:: cout << std:: endl;
    

    return 0;
}
