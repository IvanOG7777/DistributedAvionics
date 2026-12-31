//
// Created by elder on 12/29/2026.
//

#include "../include/virtual_uart.h"

precise_microseconds time_per_bit(double baud_rate) {
    if (baud_rate == 0) {
        return precise_microseconds(0.0);
    }

    auto d_seconds = std::chrono::duration<double>(1.0/baud_rate);

    return std::chrono::duration_cast<precise_microseconds>(d_seconds);
}

precise_microseconds time_per_byte(double baud_rate) {
    if (baud_rate == 0) {
        return precise_microseconds(0.0);
    }

    auto d_seconds = std::chrono::duration<double>(10.0/baud_rate);

    return std::chrono::duration_cast<precise_microseconds>(d_seconds);
}

precise_microseconds time_per_packet(double baud_rate, Packet &packet) {
    if (baud_rate == 0) {
        return precise_microseconds(0.0);
    }

    double header_bytes = 4.0;
    double length_bytes = (double)packet.payload_length;
    auto total_bits = (header_bytes + length_bytes) * 10.0;

    auto d_seconds = precise_microseconds(total_bits / baud_rate);

    return std::chrono::duration_cast<precise_microseconds>(d_seconds);
}
