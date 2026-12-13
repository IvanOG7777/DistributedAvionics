//
// Created by elder on 12/11/2026.
//

#pragma once
#include <chrono>

class Clock {
private:
    std::chrono::steady_clock::time_point start;

    std:: chrono::milliseconds elapsed_time_milliseconds;
    std:: chrono::microseconds elapsed_time_microseconds;
public:

    Clock();

    void set_start();
    void reset();

    std:: chrono::milliseconds get_elapsed_milliseconds();
    std:: chrono::microseconds get_elapsed_microseconds();

    std:: chrono::milliseconds get_execution_end_time(std:: chrono::steady_clock::time_point passed_start);

    std:: chrono::milliseconds get_execution_length(std:: chrono::steady_clock::time_point end);

    std:: chrono::steady_clock::time_point get_start();
};