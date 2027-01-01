//
// Created by elder on 12/29/2026.
//

#include "../include/byte_utils.h"
#include "../include/virtual_uart.h"
#include "../include/packet.h"
#include "../include/ring_buffer.h"

int main() {

    Packet packet;
    Packet packet2;
    Packet streamed_packet;
    VirtualUART virtual_uart;

    packet.start = 0xAA;
    packet.message_type = 0x03;
    packet.payload_length = 0x01;
    packet.payload_bytes[0] = 0x55;
    auto serialized = serialization(packet);
    packet.checksum_value = serialized.back();

    packet2.start = 0xAA;
    packet2.message_type = 0x05;
    packet.payload_length = 0x00;
    auto serialized2 = serialization(packet2);
    // serialized2.back() = 0x04;
    packet2.checksum_value = serialized2.back();

    // all bytes sent into tx at time 0;
    // Sequentially each byte should finish every 1041.667ms
    for (auto &byte : serialized) {
        virtual_uart.write_byte(byte, std::chrono::microseconds(0));
    }

    for (auto &byte : serialized2) {
        virtual_uart.write_byte(byte, std::chrono::microseconds(0));
    }

    for (int i = 0; i < 23; i++) {
        virtual_uart.write_byte((uint8_t)i, std::chrono::microseconds(0));
    }

    auto current_time = std::chrono::microseconds(500);
    uint8_t return_byte;
    while (current_time <= std::chrono::microseconds(34000)) {
        virtual_uart.update(current_time);
        // if (virtual_uart.read_byte(return_byte)) {
        //     auto result = stream_packet(return_byte, streamed_packet);
        //     if (result.fsm_state == COMPLETE) {
        //         std:: cout << "Finished a packet at: " << current_time << std:: endl;
        //         auto streamed_packet_result = serialization(streamed_packet);
        //         std:: cout << "Streamed packet details: " << std:: endl;
        //         for (auto &byte : streamed_packet_result) {
        //             std:: cout << (int)byte << " ";
        //         }
        //         std:: cout << std:: endl;
        //     }
        //
        //     if (result.fsm_state == INVALID) {
        //         std:: cout << "A packet is corrupted" << std:: endl;
        //     }
        // }
        current_time += std::chrono::microseconds(500);
    }

    for (int i = 0; i < 2; i++) {
        virtual_uart.write_byte((uint8_t)i, std::chrono::microseconds(0));
    }
    while (current_time <= std::chrono::microseconds(37000)) {
        virtual_uart.update(current_time);
        current_time += std::chrono::microseconds(500);
    }

    virtual_uart.print_statistics();


    return 0;
}
