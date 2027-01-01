//
// Created by elder on 12/29/2026.
//

#ifndef DISTRIBUTEDAVIONICS_VIRTUAL_UART_H
#define DISTRIBUTEDAVIONICS_VIRTUAL_UART_H

#include <chrono>
#include "packet.h"
#include "ring_buffer.h"

using precise_microseconds = std::chrono::duration<double, std::micro>;

precise_microseconds time_per_bit(double baud_rate);
precise_microseconds time_per_byte(double baud_rate);
precise_microseconds time_per_packet(double baud_rate, Packet &packet);
double byte_throughput(double baud_rate);

class VirtualUART {
private:

    bool currently_transmitting;
    unsigned int bytes_queued;
    unsigned int bytes_transmitted;
    unsigned int bytes_received;
    unsigned int bytes_read;
    unsigned int tx_overflow_count;
    unsigned int rx_overflow_count;
    double baud_rate;

    RingBuffer TX;
    RingBuffer RX;

    precise_microseconds transmission_duration{};
    precise_microseconds next_completion_time{};

public:
    VirtualUART();

    bool write_byte(uint8_t byte, std:: chrono::microseconds current_time);
    bool read_byte(uint8_t &byte);
    int available();
    void update(std:: chrono::microseconds current_time);

    void print_buffer(const char *buffer_type);
    void print_statistics();
};


#endif //DISTRIBUTEDAVIONICS_VIRTUAL_UART_H