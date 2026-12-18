//
// Created by elder on 12/12/2026.
//

#include "../include/clock.h"

Clock::Clock() {
    start = std::chrono::steady_clock::now();
    elapsed_time_milliseconds = std::chrono::milliseconds(0);
    elapsed_time_microseconds = std::chrono::microseconds(0);
}

void Clock::set_start() {
    start = std::chrono::steady_clock::now();
}

void Clock::reset() {
    start = std::chrono::steady_clock::now();
    elapsed_time_milliseconds = std::chrono::milliseconds(0);
    elapsed_time_microseconds = std::chrono::microseconds(0);
}

std::chrono::milliseconds Clock::get_elapsed_milliseconds() {
    auto end = std::chrono::steady_clock::now();

    auto elapsed_time = end - start;

    auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed_time);
    return milliseconds;
}

std::chrono::microseconds Clock::get_elapsed_microseconds() {
    auto end = std::chrono::steady_clock::now();

    auto elapsed_time = end - start;

    auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(elapsed_time);
    return microseconds;
}

std::chrono::milliseconds Clock::get_execution_end_time(std:: chrono::steady_clock::time_point passed_start) {
    auto end = std:: chrono::steady_clock::now();

    auto elapsed_time = end - passed_start;

    auto milliseconds = std:: chrono::duration_cast<std::chrono::milliseconds>(elapsed_time);

    return milliseconds;
}

std::chrono::steady_clock::time_point Clock::get_start() {
    return std::chrono::steady_clock::now();
}
