//
// Created by elder on 12/11/2026.
//

#include <iostream>
#include <chrono>

#include "../include/clock.h"

int SIZE = 256;

struct record_t {
    std:: vector<std::chrono::milliseconds> release_times;
    std:: vector<std::chrono::milliseconds> start_times;
    std:: vector<std::chrono::milliseconds> end_times;
    std:: vector<std::chrono::milliseconds> latencies;
    std:: vector<std::chrono::milliseconds> execution_times;
    int period = 0;

    record_t () {
        release_times.reserve(SIZE);
        start_times.reserve(SIZE);
        end_times.reserve(SIZE);
        latencies.reserve(SIZE);
        execution_times.reserve(SIZE);
    }
};

void sensor_task(int &count, std::chrono::milliseconds &executed) {
    std:: cout << "Executed at: [" << executed.count() << "] sensor_task Executed. Count: " << count++ << std:: endl;
}

void communication_task(int &count, std::chrono::milliseconds &executed) {
    std:: cout << "Executed at: [" << executed.count() << "] communication_task Executed. Count: " << count++ << std:: endl;
}

void battery_task(int &count, std::chrono::milliseconds &executed) {
    std:: cout << "Executed at: [" << executed.count() << "] battery_task Executed. Count: " << count++ << std:: endl;
}

int main() {
    Clock clock;
    record_t sensor_record;
    record_t communication_record;
    record_t battery_record;

    int start = 100;

    int sensor_count = 0;
    int communication_count = 0;
    int battery_count = 0;

    int sensor_period = 10;
    int communication_period = 50;
    int battery_period = 100;

    std::chrono::milliseconds sensor_execution(sensor_period);
    std::chrono::milliseconds communication_execution(communication_period);
    std::chrono::milliseconds battery_execution(battery_period);

    while (clock.get_elapsed_milliseconds().count() <= 5000) {
        auto current_ms = clock.get_elapsed_milliseconds();

        if (current_ms.count() >= sensor_execution.count()) {
            sensor_task(sensor_count, current_ms);
            sensor_period += 10;
            sensor_execution = std::chrono::milliseconds(sensor_period);
        }

        if (current_ms.count() >= communication_execution.count()) {
            communication_task(communication_count, current_ms);
            communication_period += 50;
            communication_execution = std::chrono::milliseconds(communication_period);
        }

        if (current_ms.count() >= battery_execution.count()) {
            battery_task(battery_count, current_ms);
            battery_period += 100;
            battery_execution = std::chrono::milliseconds(battery_period);
        }
    }

    std:: cout << "Final counts" << std:: endl;
    std:: cout << "Sensor: " << sensor_count << std:: endl;
    std:: cout << "Communication: " << communication_count << std:: endl;
    std:: cout << "Battery: " << battery_count << std:: endl;
}