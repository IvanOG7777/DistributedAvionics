//
// Created by Ivan on 12/17/2026.
//

#include <iostream>
#include "../include/virtual_clock.h"

Virtual_Clock::Virtual_Clock() {
    timestamp = std::chrono::microseconds(0);
    negative_times = {};
}

void Virtual_Clock::advance(std::chrono::microseconds advance_time) {
    if (advance_time < std::chrono::microseconds(0)) {
        negative_times.emplace_back(advance_time);
        return;
    }
    timestamp += advance_time;
    std::cout << "Advance by " << advance_time << " ms: " << timestamp << std::endl;
}

void Virtual_Clock::reset() {
    timestamp = std::chrono::microseconds(0);
}

const std::vector<std::chrono::microseconds> &Virtual_Clock::get_negative_times() {
    return negative_times;
}

std::chrono::microseconds Virtual_Clock::get_timestamp() {
    return timestamp;
}
