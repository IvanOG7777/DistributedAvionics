//
// Created by elder on 12/29/2026.
//

#include "../include/virtual_uart.h"

precise_microseconds time_per_bit(double baud_rate) {
    if (baud_rate <= 0) {
        return precise_microseconds(0.0);
    }

    auto d_seconds = std::chrono::duration<double>(1.0/baud_rate);

    return std::chrono::duration_cast<precise_microseconds>(d_seconds);
}

precise_microseconds time_per_byte(double baud_rate) {
    if (baud_rate <= 0) {
        return precise_microseconds(0.0);
    }

    auto d_seconds = std::chrono::duration<double>(10.0/baud_rate);

    return std::chrono::duration_cast<precise_microseconds>(d_seconds);
}

precise_microseconds time_per_packet(double baud_rate, Packet &packet) {
    if (baud_rate <= 0) {
        return precise_microseconds(0.0);
    }

    double header_bytes = 4.0;
    double length_bytes = (double)packet.payload_length;
    auto total_bits = (header_bytes + length_bytes) * 10.0;

    auto d_seconds = std::chrono::duration<double>(total_bits / baud_rate);

    return std::chrono::duration_cast<precise_microseconds>(d_seconds);
}

double byte_throughput(double baud_rate) {
    if (baud_rate <= 0) {
        return 0.0;
    }
    return baud_rate / 10.0;
}


VirtualUART::VirtualUART() {
    currently_transmitting = false;
    bytes_queued = 0;
    bytes_transmitted = 0;
    bytes_received = 0;
    bytes_read = 0;
    tx_overflow_count = 0;
    rx_overflow_count = 0;
    baud_rate = 9600;

    TX = {};
    RX = {};

    transmission_duration = time_per_byte(baud_rate);
    next_completion_time = precise_microseconds(0);
}

bool VirtualUART::write_byte(uint8_t byte, std::chrono::microseconds current_time) {
    update(current_time);
    // "signal" UART that we are transmitting
    if (currently_transmitting == false) {
        if (!TX.push(byte)) return false; // if buffer full return early
        currently_transmitting = true;
        next_completion_time = transmission_duration + current_time;
        return true;
    }

    // already transmitting, just try to input byte
    if (!TX.push(byte)) return false;

    return true;
}

bool VirtualUART::read_byte(uint8_t &byte) {
    if (!RX.pop(byte)) return false;

    return true;
}

int VirtualUART::available() {
    return RX.size();
}

void VirtualUART::update(std::chrono::microseconds current_time) {
    if (currently_transmitting == false) return;

    uint8_t result_byte;
    while (current_time >= next_completion_time && currently_transmitting == true) {

        // if successful pop from TX
        if (TX.pop(result_byte)) {
            // Try to push into RX buffer
            if (!RX.push(result_byte)) {
                //RX is full do nothing
            }
        }

        if (TX.is_empty()) {
            currently_transmitting = false; // stop transmitting
            return;
        }

        next_completion_time += transmission_duration;
    }
}

void VirtualUART::print_buffer(const char *buffer_type) {
    if (strcmp(buffer_type, "TX") == 0) {
        TX.print_buffer();
    }
    if (strcmp(buffer_type, "RX") == 0) {
        RX.print_buffer();
    }
}
