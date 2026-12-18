//
// Created by Ivan on 12/17/2026.
//

#pragma once
#include <chrono>

class Virtual_Clock {
private:
    std:: chrono::microseconds timestamp = {};
    std:: chrono::milliseconds total_execution_time = {};

public:

    Virtual_Clock(std::chrono::milliseconds execution_time);

    void advance(std::chrono::milliseconds advance_time);

    std::chrono::milliseconds get_execution_time();

    std::chrono::microseconds get_timestamp();
};