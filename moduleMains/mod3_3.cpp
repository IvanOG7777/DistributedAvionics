//
// Created by elder on 12/29/2026.
//

#include "../include/byte_utils.h"
#include "../include/virtual_uart.h"
#include "../include/packet.h"
#include "../include/ring_buffer.h"

int main() {
    VirtualUART UART;
    auto current_time = std::chrono::microseconds(0);
    UART.write_byte(0xAA, current_time);
    UART.write_byte(0x03, current_time);
    UART.write_byte(0x01, current_time);
    UART.write_byte(0x55, current_time);

    UART.update(std::chrono::microseconds(500));
    std::cout << UART.available() << std::endl;
    UART.update(std::chrono::microseconds(1000));
    std::cout << UART.available() << std::endl;
    UART.update(std::chrono::microseconds(1500));
    std::cout << UART.available() << std::endl;

    return 0;
}
