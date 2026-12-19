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
    std:: vector<std:: chrono::microseconds> deadline_miss_durations;

    record_t () {
        release_times.reserve(256);
        start_times.reserve(256);
        end_times.reserve(256);
        latencies.reserve(256);
        response_times.reserve(256);
        execution_times.reserve(256);
        deadline_miss_durations.reserve(256);
    }

    void resize_vectors(int size) {
        release_times.reserve(size);
        start_times.reserve(size);
        end_times.reserve(size);
        latencies.reserve(size);
        response_times.reserve(size);
        execution_times.reserve(size);
        deadline_miss_durations.reserve(size);
    }
};

struct task_t {
    int task_id;
    int total_executions;
    int priority;
    int deadline_misses;
    const char *task_name;
    std:: chrono::microseconds period{};
    std:: chrono::microseconds relative_deadline{};
    std:: chrono::microseconds absolute_deadline{};
    std:: chrono::microseconds next_release{};
    std:: chrono::microseconds execution_duration = {};
    record_t record;
    void (*func_pointer_c_style)(); // pointer to function that takes nothing and return nothing
    std:: function<void()> functional_function_pointer;

    task_t() {
        task_id = -1;
        total_executions = 0;
        priority = -1;
        task_name = "";
        period = std::chrono::microseconds(0);
        relative_deadline = std::chrono::microseconds(0);
        absolute_deadline = std::chrono::microseconds(0);
        next_release = std::chrono::microseconds(0);
        execution_duration = std::chrono::microseconds(0);
        record = {};
        func_pointer_c_style = nullptr;
        functional_function_pointer = nullptr;
        deadline_misses = 0;
    }

    task_t(
        int passed_id,
        const char *passed_name,
        int passed_priority,
        std:: chrono::microseconds passed_period,
        std:: chrono::microseconds passed_relative_deadline,
        std::chrono::microseconds passed_release
        ) {
        task_id = passed_id;
        task_name = passed_name;
        priority = passed_priority;
        period = passed_period;
        deadline_misses = 0;
        relative_deadline = passed_relative_deadline;
        next_release = passed_release;
        execution_duration = std::chrono::microseconds(0);
        absolute_deadline = next_release + relative_deadline;
        total_executions = 0;
        func_pointer_c_style = nullptr;
        functional_function_pointer = nullptr;
    }

    void reset() {
        total_executions = 0;
        next_release = std::chrono::microseconds(0);
        absolute_deadline = next_release + relative_deadline;
    }

};