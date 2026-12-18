//
// Created by Ivan on 12/17/2026.
//

#include <iostream>
#include "../include/virtual_clock.h"

Virtual_Clock::Virtual_Clock(std::chrono::milliseconds execution_time) {
    total_execution_time = execution_time;
    timestamp = std::chrono::microseconds(0);
}

void Virtual_Clock::advance(std::chrono::milliseconds advance_time) {
    if (advance_time < std::chrono::milliseconds(0)) return;
    std::cout << "Advance by " << advance_time << " ms: " << timestamp << std::endl;
    timestamp += advance_time;
}

std::chrono::milliseconds Virtual_Clock::get_execution_time() {
    return total_execution_time;
}

std::chrono::microseconds Virtual_Clock::get_timestamp() {
    return timestamp;
}
