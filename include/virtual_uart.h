//
// Created by elder on 12/29/2026.
//

#ifndef DISTRIBUTEDAVIONICS_VIRTUAL_UART_H
#define DISTRIBUTEDAVIONICS_VIRTUAL_UART_H

#include <chrono>
#include "packet.h"

using precise_microseconds = std::chrono::duration<double, std::micro>;

precise_microseconds time_per_bit(double baud_rate);
precise_microseconds time_per_byte(double baud_rate);
precise_microseconds time_per_packet(double baud_rate, Packet &packet);


#endif //DISTRIBUTEDAVIONICS_VIRTUAL_UART_H