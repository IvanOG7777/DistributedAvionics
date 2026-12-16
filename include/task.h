//
// Created by Ivan on 12/15/2026.
//

#pragma once
#include <vector>
#include <chrono>
#include <functional>

struct record_t {
    std:: vector<std::chrono::microseconds> release_times;
    std:: vector<std::chrono::microseconds> start_times;
    std:: vector<std::chrono::microseconds> end_times;
    std:: vector<std::chrono::microseconds> latencies;
    std:: vector<std::chrono::microseconds> response_times;
    std:: vector<std::chrono::microseconds> execution_times;
    std:: vector<std:: chrono::microseconds> deadline_misses;

    record_t () {
        release_times.reserve(256);
        start_times.reserve(256);
        end_times.reserve(256);
        latencies.reserve(256);
        response_times.reserve(256);
        execution_times.reserve(256);
        deadline_misses.reserve(256);
    }

    void resize_vectors(int size) {
        release_times.reserve(size);
        start_times.reserve(size);
        end_times.reserve(size);
        latencies.reserve(size);
        execution_times.reserve(size);
        deadline_misses.reserve(size);
    }
};

struct task_t {
    int task_id;
    int total_executions;
    int priority;
    const char *task_name;
    std:: chrono::microseconds period;
    std:: chrono::microseconds relative_deadline;
    std:: chrono::microseconds absolute_deadline;
    std:: chrono::microseconds release;
    record_t record;
    void (*func_pointer_c_style)(); // pointer to function that takes nothing and return nothing
    std:: function<void()> functional_function_pointer;

};