//
// Created by Ivan on 12/17/2026.
//

#include "../include/virtual_clock.h"

Virtual_Clock::Virtual_Clock(std::chrono::milliseconds advance_time, std::chrono::milliseconds execution_time) {
    start = std::chrono::steady_clock::now();
    advance_in_milliseconds = advance_time;
    advance_in_microseconds = std::chrono::duration_cast<std::chrono::microseconds>(advance_time);
    total_execution_time = execution_time;

    
}

void Virtual_Clock::set_start() {
    start = std::chrono::steady_clock::now();

}

