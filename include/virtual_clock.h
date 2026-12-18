//
// Created by Ivan on 12/17/2026.
//

#pragma once
#include <chrono>

class Virtual_Clock {
private:
    std:: chrono::steady_clock::time_point start;
    std:: chrono::milliseconds advance_in_milliseconds;
    std:: chrono::microseconds advance_in_microseconds;
    std:: chrono::milliseconds total_execution_time;

    std:: chrono::milliseconds milliseconds_timestamp;
    std:: chrono::microseconds microseconds_timestamp;

public:

    Virtual_Clock(std::chrono::milliseconds advance_time, std::chrono::milliseconds execution_time);

    void set_start();

    void advance();

    std:: chrono::milliseconds milliseconds_timestamp();
    std::chrono::microseconds microseconds_timestamp();
};