//
// Created by elder on 12/11/2026.
//

#include <iostream>
#include <chrono>
#include <thread>

#include "../include/clock.h"

int SIZE = 256;

struct record_t {
    std:: vector<std::chrono::microseconds> release_times;
    std:: vector<std::chrono::microseconds> start_times;
    std:: vector<std::chrono::microseconds> end_times;
    std:: vector<std::chrono::microseconds> latencies;
    std:: vector<std::chrono::microseconds> execution_times;
    int total_executions = 0;

    record_t () {
        release_times.resize(SIZE);
        start_times.resize(SIZE);
        end_times.resize(SIZE);
        latencies.resize(SIZE);
        execution_times.resize(SIZE);
    }

    void resize_vectors() {
        SIZE *= 2;
        release_times.resize(SIZE);
        start_times.resize(SIZE);
        end_times.resize(SIZE);
        latencies.resize(SIZE);
        execution_times.resize(SIZE);
    }
};

void sensor_task(std::chrono::microseconds &start, int &count) {
    std:: cout << "Executed at: [" << start << "] sensor_task Executed. Count: " << count << std:: endl;
}

void communication_task(int &count, std::chrono::milliseconds executed) {
    std:: cout << "Executed at: [" << executed.count() << "] communication_task Executed. Count: " << count << std:: endl;
}

void battery_task(int &count, std::chrono::milliseconds executed) {
    std:: cout << "Executed at: [" << executed.count() << "] battery_task Executed. Count: " << count << std:: endl;
}

int main() {
    Clock clock;
    record_t sensor_record;
    record_t communication_record;
    record_t battery_record;

    int sensor_count = 0;
    int communication_count = 0;
    int battery_count = 0;

    auto sensor_period = std::chrono::microseconds(100000);
    int communication_period = 50;
    int battery_period = 100;

    while (clock.get_elapsed_milliseconds().count() <= 5000) {

        // check time against period release
        if (clock.get_elapsed_microseconds().count() >= sensor_period.count()) {

            auto start = clock.get_elapsed_microseconds();
            sensor_task(start, sensor_count); // launch task;
            auto end = clock.get_elapsed_microseconds();

            auto duration = end - start; // elapsed time

            if (sensor_count == SIZE) {
                sensor_record.resize_vectors();
            }

            auto latency = start - sensor_period;



            // Push values to respective arrays
            sensor_record.release_times[sensor_count] = (sensor_period);
            sensor_record.start_times[sensor_count] = (start);
            sensor_record.end_times[sensor_count] = (end);
            sensor_record.latencies[sensor_count] = latency;
            sensor_record.execution_times[sensor_count] = (duration);
            sensor_record.total_executions++;

            // add and store to next period release
            sensor_period = std:: chrono::microseconds(sensor_period.count() + 100000);

            sensor_count++;
        }

        // if (clock.get_elapsed_milliseconds().count() >= communication_execution.count()) {
        //     communication_task(communication_count, clock.get_execution_start_time());
        //     communication_period += 50;
        //     communication_execution = std::chrono::milliseconds(communication_period);
        // }
        //
        // if (clock.get_elapsed_milliseconds().count() >= battery_execution.count()) {
        //     battery_task(battery_count, clock.get_execution_start_time());
        //     battery_period += 100;
        //     battery_execution = std::chrono::milliseconds(battery_period);
        // }
    }

    auto average_latency = std:: chrono::microseconds(0);
    auto max_latency = std:: chrono::microseconds(0);

    std:: cout << std:: endl;
    std:: cout << "Sensor record details:" << std:: endl;
    for (int i = 0; i < sensor_count; i++) {
        std:: cout << "Scheduled Release: " << sensor_record.release_times[i] << std:: endl;
        std:: cout << "Start Time: " << sensor_record.start_times[i] << std:: endl;
        std:: cout << "End Time: " << sensor_record.end_times[i] << std:: endl;
        std:: cout << "Latency: " << sensor_record.latencies[i] << std:: endl;
        std:: cout << "Execution Time: " << sensor_record.execution_times[i] << std:: endl;
        if (sensor_record.latencies[i] >= max_latency) {
            max_latency = sensor_record.latencies[i];
        }
        average_latency += sensor_record.latencies[i];
        std:: cout << std:: endl;
    }
    std:: cout << std:: endl;
    std:: cout << "Total Executions for sensor: " << sensor_record.total_executions << std:: endl;
    std:: cout << "Max Latency: " << max_latency << std:: endl;
    average_latency /= sensor_count;
    std:: cout << "Average Latency: " << average_latency << std:: endl;

}