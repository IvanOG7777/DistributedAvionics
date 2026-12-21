//
// Created by Ivan on 12/15/2026.
//

#pragma once
#include <vector>
#include <chrono>
#include <functional>

enum Scheduler_State {
    SCHEDULER_WAITING_RELEASE,
    READY,
    RUNNING,
    BLOCKED,
    YIELDED,
    SLEEPING,
    COMPLETED,
};

enum FSM_State {
    FSM_WAITING_RELEASE,
    SEND_REQUEST,
    WAIT_RESPONSE,
    PROCESS_RESPONSE,
};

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

    void clear_record() {
        release_times.clear();
        start_times.clear();
        end_times.clear();
        latencies.clear();
        response_times.clear();
        execution_times.clear();
        deadline_miss_durations.clear();
    }
};

struct Task_Result {
    Scheduler_State result_status = SCHEDULER_WAITING_RELEASE;
    std:: chrono::microseconds execution_duration = std::chrono::microseconds(0);
    std:: chrono::microseconds wait_duration = std::chrono::microseconds(0);
};

struct task_t {
    int task_id;
    int total_executions;
    int priority;
    int deadline_misses;
    const char *task_name;

    Scheduler_State scheduler_state;
    FSM_State fsm_state;

    std:: chrono::microseconds original_release = {};

    std:: chrono::microseconds period{};
    std:: chrono::microseconds relative_deadline{};
    std:: chrono::microseconds absolute_deadline{};
    std:: chrono::microseconds next_release{};
    std:: chrono::microseconds execution_duration = {};
    std:: chrono::microseconds current_job_release = {};
    std:: chrono::microseconds wake_up_time = {};
    std:: chrono::microseconds first_start_time = {};
    std:: chrono::microseconds accumulated_cpu_execution = {};
    std:: chrono::microseconds accumulated_blocked_time = {};
    std:: chrono::microseconds accumulated_ready_time = {};

    Task_Result (*function_pointer)(task_t &task); // pointer to function that takes a task reference and returns a Task_Result
    record_t record;
    Task_Result task_result;

    task_t() {
        task_id = -1;
        total_executions = 0;
        priority = -1;
        deadline_misses = 0;
        task_name = "";

        scheduler_state = SCHEDULER_WAITING_RELEASE;
        fsm_state = FSM_WAITING_RELEASE;

        original_release = std::chrono::microseconds(0);

        period = std::chrono::microseconds(0);
        relative_deadline = std::chrono::microseconds(0);
        absolute_deadline = std::chrono::microseconds(0);
        next_release = std::chrono::microseconds(0);
        execution_duration = std::chrono::microseconds(0);
        current_job_release = std::chrono::microseconds(0);
        wake_up_time = std::chrono::microseconds(0);
        first_start_time = std::chrono::microseconds(0);
        accumulated_cpu_execution = std::chrono::microseconds(0);
        accumulated_blocked_time = std::chrono::microseconds(0);
        accumulated_ready_time = std::chrono::microseconds(0);

        function_pointer = nullptr;
        record = {};
        task_result = {};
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
        total_executions = 0;
        priority = passed_priority;
        deadline_misses = 0;
        task_name = passed_name;

        scheduler_state = SCHEDULER_WAITING_RELEASE;
        fsm_state = FSM_WAITING_RELEASE;

        original_release = passed_release;

        period = passed_period;
        relative_deadline = passed_relative_deadline;
        next_release = passed_release;
        absolute_deadline = next_release + relative_deadline;

        execution_duration = std::chrono::microseconds(0);
        current_job_release = std::chrono::microseconds(0);
        wake_up_time = std::chrono::microseconds(0);
        first_start_time = std::chrono::microseconds(0);
        accumulated_cpu_execution = std::chrono::microseconds(0);
        accumulated_blocked_time = std::chrono::microseconds(0);
        accumulated_ready_time = std::chrono::microseconds(0);

        function_pointer = nullptr;
        record = {};
        task_result = {};
    }

    void reset() {
        total_executions = 0;
        deadline_misses = 0;

        next_release = original_release;
        absolute_deadline = next_release + relative_deadline;

        scheduler_state = SCHEDULER_WAITING_RELEASE;
        fsm_state = FSM_WAITING_RELEASE;

        current_job_release = std::chrono::microseconds(0);
        wake_up_time = std::chrono::microseconds(0);
        first_start_time = std::chrono::microseconds(0);
        accumulated_cpu_execution = std::chrono::microseconds(0);
        accumulated_blocked_time = std::chrono::microseconds(0);
        accumulated_ready_time = std::chrono::microseconds(0);

        record.clear_record();
        task_result = {};
    }
};