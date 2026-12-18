//
// Created by elder on 12/17/2026.
//
#include <chrono>
#include "../include/virtual_clock.h"

int main() {

    auto execution_time = std::chrono::milliseconds(14);
    Virtual_Clock virtual_clock (execution_time);

    while (virtual_clock.get_timestamp() <= execution_time) {
        virtual_clock.advance(std::chrono::milliseconds(2));
    }

    return 0;
}