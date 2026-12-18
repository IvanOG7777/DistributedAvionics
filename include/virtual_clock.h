//
// Created by Ivan on 12/17/2026.
//

#pragma once
#include <chrono>
#include <vector>

class Virtual_Clock {
private:
    std:: chrono::microseconds timestamp = {};
    std:: vector<std::chrono::microseconds> negative_times;

public:

    Virtual_Clock();

    void advance(std::chrono::microseconds advance_time);

    void reset();

    const std::vector<std::chrono::microseconds> &get_negative_times();

    std::chrono::microseconds get_timestamp();
};