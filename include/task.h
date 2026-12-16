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
    std:: vector<std::chrono::microseconds> execution_times;
    std:: vector<std:: chrono::microseconds> deadline_misses;
    int total_executions = 0;

    record_t () {
        release_times.resize(256);
        start_times.resize(256);
        end_times.resize(256);
        latencies.resize(256);
        execution_times.resize(256);
        deadline_misses.resize(256);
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

struct task_t {
    int task_id;
    int total_executions;
    int priority;
    const char *task_name;
    std:: chrono::microseconds period;
    std:: chrono::microseconds relative_deadline;
    std:: chrono::microseconds next_release;
    record_t record;
    void (*func_pointer_c_style)(); // pointer to function that takes nothing and return nothing
    std:: function<void()> functional_function_pointer;

};