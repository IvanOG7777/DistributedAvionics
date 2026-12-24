//
// Created by elder on 12/11/2026.
//

#include <iostream>
#include <chrono>
#include <thread>
#include <vector>

#include "../include/clock.h"

int SENSOR_SIZE = 256;
int COMMUNICATION_SIZE = 256;
int BATTERY_SIZE = 256;

struct record_t {
    std:: vector<std::chrono::microseconds> release_times;
    std:: vector<std::chrono::microseconds> start_times;
    std:: vector<std::chrono::microseconds> end_times;
    std:: vector<std::chrono::microseconds> latencies;
    std:: vector<std::chrono::microseconds> execution_times;
    std:: vector<std:: chrono::microseconds> deadline_misses;
    int total_executions = 0;

    record_t (int size) {
        release_times.resize(size);
        start_times.resize(size);
        end_times.resize(size);
        latencies.resize(size);
        execution_times.resize(size);
        deadline_misses.resize(size);
    }

    void resize_vectors(int size) {
        release_times.resize(size);
        start_times.resize(size);
        end_times.resize(size);
        latencies.resize(size);
        execution_times.resize(size);
        deadline_misses.resize(size);
    }
};

void sensor_task(std::chrono::microseconds &start, int &count) {
    std:: cout << "Executed at: [" << start << "] sensor_task Executed. Count: " << count << std:: endl;
}

void communication_task(std::chrono::microseconds start, int &count) {
    // std::this_thread::sleep_for(std::chrono::milliseconds(30));
    std:: cout << "Executed at: [" << start << "] communication_task Executed. Count: " << count << std:: endl;
}

void battery_task(std::chrono::microseconds start, int &count) {
    std:: cout << "Executed at: [" << start << "] battery_task Executed. Count: " << count << std:: endl;
}

int main() {
    Clock clock;
    record_t sensor_record(SENSOR_SIZE);
    record_t communication_record(COMMUNICATION_SIZE);
    record_t battery_record(BATTERY_SIZE);

    int sensor_count = 0;
    int communication_count = 0;
    int battery_count = 0;

    auto sensor_period = std::chrono::microseconds(10000);
    auto communication_period = std::chrono::microseconds(50000);
    auto battery_period = std::chrono::microseconds(100000);

    while (clock.get_elapsed_milliseconds().count() <= 5000) {

        // check time against period release
        if (clock.get_elapsed_microseconds().count() >= sensor_period.count()) {

            if (sensor_count == SENSOR_SIZE) {
                SENSOR_SIZE *= 2;
                sensor_record.resize_vectors(SENSOR_SIZE);
            }

            auto start = clock.get_elapsed_microseconds();
            sensor_task(start, sensor_count); // launch task;
            auto end = clock.get_elapsed_microseconds();

            auto duration = end - start; // elapsed time
            auto latency = start - sensor_period;
            auto deadline = std::chrono::microseconds(sensor_period.count() + 10000);

            if (end > deadline) {
                sensor_record.deadline_misses[sensor_count] = end - deadline;
            } else {
                sensor_record.deadline_misses[sensor_count] = std::chrono::microseconds(0);
            }

            // Push values to respective arrays
            sensor_record.release_times[sensor_count] = (sensor_period);
            sensor_record.start_times[sensor_count] = (start);
            sensor_record.end_times[sensor_count] = (end);
            sensor_record.latencies[sensor_count] = latency;
            sensor_record.execution_times[sensor_count] = (duration);
            sensor_record.total_executions++;

            // add and store to next period release
            sensor_period = std:: chrono::microseconds(sensor_period.count() + 10000);

            sensor_count++;
        }

        if (clock.get_elapsed_microseconds().count() >= communication_period.count()) {

            if (communication_count == COMMUNICATION_SIZE) {
                COMMUNICATION_SIZE *= 2;
                communication_record.resize_vectors(COMMUNICATION_SIZE);
            }

            auto start = clock.get_elapsed_microseconds();
            communication_task(start, communication_count); // launch task;
            auto end = clock.get_elapsed_microseconds();

            auto duration = end - start; // elapsed time
            auto latency = start - communication_period;
            auto deadline = std:: chrono::microseconds(communication_period.count() + 50000);

            if (end > deadline) {
                communication_record.deadline_misses[communication_count] = end - deadline;
            } else {
                communication_record.deadline_misses[communication_count] = std::chrono::microseconds(0);
            }

            // Push values to respective arrays
            communication_record.release_times[communication_count] = (communication_period);
            communication_record.start_times[communication_count] = (start);
            communication_record.end_times[communication_count] = (end);
            communication_record.latencies[communication_count] = latency;
            communication_record.execution_times[communication_count] = (duration);
            communication_record.total_executions++;

            // add and store to next period release
            communication_period = std:: chrono::microseconds(communication_period.count() + 50000);

            communication_count++;
        }

        if (clock.get_elapsed_microseconds().count() >= battery_period.count()) {

            if (battery_count == BATTERY_SIZE) {
                BATTERY_SIZE *= 2;
                battery_record.resize_vectors(BATTERY_SIZE);
            }

            auto start = clock.get_elapsed_microseconds();
            battery_task(start, battery_count); // launch task;
            auto end = clock.get_elapsed_microseconds();

            auto duration = end - start; // elapsed time
            auto latency = start - battery_period;
            auto deadline = std:: chrono::microseconds(battery_period.count() + 100000);

            if (end > deadline) {
                battery_record.deadline_misses[battery_count] = end - deadline;
            } else {
                battery_record.deadline_misses[battery_count] = std::chrono::microseconds(0);
            }

            // Push values to respective arrays
            battery_record.release_times[battery_count] = (battery_period);
            battery_record.start_times[battery_count] = (start);
            battery_record.end_times[battery_count] = (end);
            battery_record.latencies[battery_count] = latency;
            battery_record.execution_times[battery_count] = (duration);
            battery_record.total_executions++;

            // add and store to next period release
            battery_period = std:: chrono::microseconds(battery_period.count() + 100000);

            battery_count++;
        }
    }
    std:: cout << std:: endl;

    auto sensor_average_latency = std:: chrono::microseconds(0);
    auto sensor_max_latency = std:: chrono::microseconds(0);
    auto sensor_average_execution = std:: chrono::microseconds(0);
    auto sensor_max_execution = std:: chrono::microseconds(0);

    auto communication_average_latency = std:: chrono::microseconds(0);
    auto communication_max_latency = std:: chrono::microseconds(0);
    auto communication_average_execution = std:: chrono::microseconds(0);
    auto communication_max_execution = std:: chrono::microseconds(0);

    auto battery_average_latency = std:: chrono::microseconds(0);
    auto battery_max_latency = std:: chrono::microseconds(0);
    auto battery_average_execution = std:: chrono::microseconds(0);
    auto battery_max_execution = std:: chrono::microseconds(0);


    int sensor_deadline_miss = 0;
    int communication_deadline_miss = 0;
    int battery_deadline_miss = 0;

    // loop over executions and calculate avg and max latency and deadline misses
    for (int i = 0; i < sensor_count; i++) {
        if (sensor_record.latencies[i] >= sensor_max_latency) {
            sensor_max_latency = sensor_record.latencies[i];
        }
        sensor_average_latency += sensor_record.latencies[i];

        if (sensor_record.deadline_misses[i] > std::chrono::microseconds(0)) {
            sensor_deadline_miss++;
        }

        if (sensor_record.execution_times[i] >= sensor_max_execution) {
            sensor_max_execution = sensor_record.execution_times[i];
        }
        sensor_average_latency += sensor_record.execution_times[i];
    }

    for (int i = 0; i < communication_count; i++) {
        if (communication_record.latencies[i] >= communication_max_latency) {
            communication_max_latency = communication_record.latencies[i];
        }
        communication_average_latency += communication_record.latencies[i];

        if (communication_record.deadline_misses[i] > std::chrono::microseconds(0)) {
            communication_deadline_miss++;
        }

        if (communication_record.execution_times[i] >= communication_max_execution) {
            communication_max_execution = communication_record.execution_times[i];
        }
        communication_average_latency += communication_record.execution_times[i];
    }

    for (int i = 0; i < battery_count; i++) {
        if (battery_record.latencies[i] >= battery_max_latency) {
            battery_max_latency = battery_record.latencies[i];
        }
        battery_average_latency += battery_record.latencies[i];

        if (battery_record.deadline_misses[i] > std::chrono::microseconds(0)) {
            battery_deadline_miss++;
        }

        if (battery_record.execution_times[i] >= battery_max_execution) {
            battery_max_execution = battery_record.execution_times[i];
        }
        battery_average_latency += battery_record.execution_times[i];
    }

    sensor_average_latency /= sensor_count;
    communication_average_latency /= communication_count;
    battery_average_latency /= battery_count;

    sensor_average_execution /= sensor_count;
    communication_average_execution /= communication_count;
    battery_average_execution /= battery_count;

    // Diagnostics
    std:: cout << "Sensor Details" << std:: endl;
    std:: cout << "Sensor executions: " << sensor_record.total_executions << std:: endl;
    std:: cout << "Sensor Average latency:" << sensor_average_latency << std:: endl;
    std:: cout << "Sensor Max Latency: " << sensor_max_latency << std:: endl;
    std:: cout << "Sensor Misses: " << sensor_deadline_miss << std:: endl;
    std:: cout << "Sensor Miss rate: " << (static_cast<float>(sensor_deadline_miss) / static_cast<float>(sensor_count)) * 100.0f << std:: endl;
    std:: cout << "Sensor Average Execution: " << sensor_average_execution << std:: endl;
    std:: cout << "Sensor Max Execution: " << sensor_max_execution << std:: endl;
    std:: cout << std:: endl;

    std:: cout << "Communication Details" << std:: endl;
    std:: cout << "Communication executions: " << communication_record.total_executions << std:: endl;
    std:: cout << "Communication Average latency:" << communication_average_latency << std:: endl;
    std:: cout << "Communication Max Latency: " << communication_max_latency << std:: endl;
    std:: cout << "Communication Misses: " << communication_deadline_miss << std:: endl;
    std:: cout << "Communication Miss rate: " << (static_cast<float>(communication_deadline_miss) / static_cast<float>(communication_count)) * 100.0f << std:: endl;
    std:: cout << "Communication Average Execution: " << communication_average_execution << std:: endl;
    std:: cout << "Communication Max Execution: " << communication_max_execution << std:: endl;
    std:: cout << std:: endl;

    std:: cout << "Battery Details" << std:: endl;
    std:: cout << "Battery executions: " << battery_record.total_executions << std:: endl;
    std:: cout << "Battery Average latency:" << battery_average_latency << std:: endl;
    std:: cout << "Battery Max Latency: " << battery_max_latency << std:: endl;
    std:: cout << "Battery Misses: " << battery_deadline_miss << std:: endl;
    std:: cout << "Battery Miss rate: " << (static_cast<float>(battery_deadline_miss) / static_cast<float>(battery_count)) * 100.0f << std:: endl;
    std:: cout << "Battery Average Execution: " << battery_average_execution << std:: endl;
    std:: cout << "Battery Max Execution: " << battery_max_execution << std:: endl;


}