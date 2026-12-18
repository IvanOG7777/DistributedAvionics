//
// Created by elder on 12/17/2026.
//
#include <iostream>
#include <chrono>
#include "../include/virtual_clock.h"

int main() {

    Virtual_Clock virtual_clock;

    std:: cout << "Initial time: " << virtual_clock.get_timestamp() << std:: endl;
    virtual_clock.advance(std::chrono::microseconds(-2000));
    virtual_clock.advance(std::chrono::microseconds(0));
    virtual_clock.advance(std::chrono::microseconds(6500));
    virtual_clock.advance(std::chrono::microseconds(2000));

    virtual_clock.reset();
    std:: cout << virtual_clock.get_timestamp() << std:: endl;


    std:: cout << "Spec times" << std:: endl;
    std:: cout << "Initial time: " << virtual_clock.get_timestamp() << std:: endl;
    virtual_clock.advance(std::chrono::microseconds(2000));
    virtual_clock.advance(std::chrono::microseconds(4000));
    virtual_clock.advance(std::chrono::microseconds(6000));
    virtual_clock.advance(std::chrono::microseconds(2000));

    auto negative_times = virtual_clock.get_negative_times();

    for (int i = 0; i < negative_times.size(); i++) {
        std:: cout << negative_times[i] << std:: endl;
    }

    return 0;
}