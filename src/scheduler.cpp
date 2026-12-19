//
// Created by Ivan on 12/15/2026.
//
#include <iostream>

#include "../include/scheduler.h"

Scheduler::Scheduler(int task_count) {
    total_tasks = task_count;
    clock = {};
    virtual_clock = {};
    tasks.reserve(task_count);
}

// Registers task to the scheduler, pass in task and its function pointer
void Scheduler::register_task(task_t& task, void (*function_pointer)()) {
    if (function_pointer == nullptr) {
        std:: cerr << "Bad function pointer for task: " << task.task_name << std:: endl;
        return;
    }
    if (task.task_id < 0) {
        std:: cerr << "Task id < 0 for task: " << task.task_name << std:: endl;
        return;
    }
    task.func_pointer_c_style = function_pointer;
    tasks.emplace_back(&task);
}

// Runs scheduler for given amount of time, essentially the superloop
void Scheduler::run(std::chrono::microseconds run_time) {
    clock.reset();
    for (auto &task : tasks) {
        task->reset();
    }
    while (clock.get_elapsed_microseconds() < run_time) {
        execute_task(clock.get_elapsed_microseconds());
    }
}

void Scheduler::run_simulation(std::chrono::microseconds run_time) {
    virtual_clock.reset();
    for (auto &task : tasks) {
        task->reset();
    }
    while (virtual_clock.get_timestamp() < run_time) {
        execute_task_simulation(virtual_clock.get_timestamp(), run_time);
    }
}

void Scheduler::execute_task_simulation(std::chrono::microseconds now, std::chrono::microseconds run_time) {
    task_t *task = find_ready(now);

    // in case no task is ready adance to smallest task release time
    if (task == nullptr) {
        auto target = std::min(find_earliest_release(), run_time);
        auto advance_by = target - virtual_clock.get_timestamp();
        virtual_clock.advance(advance_by);
        return;
    }

    auto start = virtual_clock.get_timestamp();
    virtual_clock.advance(task->execution_duration);
    auto end = virtual_clock.get_timestamp();

    auto response_time = end - task->next_release;
    auto latency = start - task->next_release;
    auto execution_time = end - start;

    task->record.release_times.emplace_back(task->next_release);
    task->record.start_times.emplace_back(start);
    task->record.end_times.emplace_back(end);
    task->record.latencies.emplace_back(latency);
    task->record.response_times.emplace_back(response_time);
    task->record.execution_times.emplace_back(execution_time);

    if (end > task->absolute_deadline) {
        std:: chrono::microseconds overdue = end - task->absolute_deadline;
        task->record.deadline_miss_durations.emplace_back(overdue);
        task->deadline_misses++;
    } else {
        task->record.deadline_miss_durations.emplace_back(std:: chrono::microseconds(0));
    }

    update_task(task);
}

std::chrono::microseconds Scheduler::get_timestamp() {
    return virtual_clock.get_timestamp();
}

// Gets ready task and executes its function
void Scheduler::execute_task(std::chrono::microseconds now) {
    task_t *task = find_ready(now); // find task

    if (task == nullptr) return;
    if (task->task_id < 0) return;

    std::chrono::microseconds start = clock.get_elapsed_microseconds();
    task->func_pointer_c_style(); // call its function
    std::chrono::microseconds end = clock.get_elapsed_microseconds();

    // gather task details below.

    std:: chrono::microseconds response_time = end - task->next_release;
    std:: chrono::microseconds execution_time = end - start; // TODO change to real cpu work time in case function is in waiting state, for now this is ok
    std:: chrono::microseconds latency = start - task->next_release;

    task->record.release_times.emplace_back(task->next_release);
    task->record.start_times.emplace_back(start);
    task->record.end_times.emplace_back(end);
    task->record.latencies.emplace_back(latency);
    task->record.response_times.emplace_back(response_time);
    task->record.execution_times.emplace_back(execution_time);

    if (end > task->absolute_deadline) {
        std:: chrono::microseconds overdue = end - task->absolute_deadline;
        task->record.deadline_miss_durations.emplace_back(overdue);
        task->deadline_misses++;
    } else {
        task->record.deadline_miss_durations.emplace_back(std:: chrono::microseconds(0));
    }

    update_task(task); // update variables
}

// Updates tasks times after execution
void Scheduler::update_task(task_t *task) {
    task->next_release += task->period;
    task->absolute_deadline = task->next_release + task->relative_deadline;
    task->total_executions++;
}

// Find a ready task in tasks vector, returns nullptr if none are ready
task_t* Scheduler::find_ready(std::chrono::microseconds now) {
    for (size_t i = 0; i < tasks.size(); i++) {
        if (now >= tasks[i]->next_release) {
            return tasks[i];
        }
    }

    return nullptr;
}

std::chrono::microseconds Scheduler::find_earliest_release() {
    std::chrono::microseconds smallest_release = std::chrono::microseconds::max();

    for (auto &task : tasks) {
        if (task->next_release < smallest_release) {
            smallest_release = task->next_release;
        }
    }

    return smallest_release;
}


void Scheduler::generate_report(task_t& task) {


    std:: chrono::microseconds average_latency = std::chrono::microseconds(0);
    std:: chrono::microseconds max_latency = std::chrono::microseconds(0);
    std:: chrono::microseconds average_execution = std::chrono::microseconds(0);
    std:: chrono::microseconds max_execution = std::chrono::microseconds(0);
    std:: chrono::microseconds average_deadline_miss = std::chrono::microseconds(0);
    std:: chrono::microseconds max_deadline_miss = std::chrono::microseconds(0);

    for (int i = 0; i < task.total_executions; i++) {
        if (task.record.deadline_miss_durations[i] >= max_deadline_miss) {
            max_deadline_miss = task.record.deadline_miss_durations[i];
        }
        if (task.record.latencies[i] >= max_latency) {
            max_latency = task.record.latencies[i];
        }
        if (task.record.execution_times[i] >= max_execution) {
            max_execution = task.record.execution_times[i];
        }

        average_latency += task.record.latencies[i];
        average_execution += task.record.execution_times[i];
        average_deadline_miss += task.record.deadline_miss_durations[i];
    }

    if (task.total_executions > 0) {
        average_latency /= task.total_executions;
        average_execution /= task.total_executions;
        average_deadline_miss /= task.total_executions;
    }

    std::cout << "Id: " << task.task_id << std::endl;
    std::cout << "Name: " << task.task_name << std::endl;
    std::cout << "Period: " << task.period << std::endl;
    std::cout << "Relative Deadline: " << task.relative_deadline << std::endl;
    std::cout << "Release Time: " << task.next_release << std::endl;
    std::cout << "Total Executions: " << task.total_executions << std::endl;
    std:: cout << "Max Latency: " << max_latency << std:: endl;
    std:: cout << "Max Execution: " << max_execution << std:: endl;
    std:: cout << "Max Deadline: " << max_deadline_miss << std:: endl;
    std:: cout << "Average Latency: " << average_latency << std:: endl;
    std:: cout << "Average Execution: " << average_execution << std:: endl;
    std:: cout << "Average Deadline: " << average_deadline_miss << std:: endl;
    std:: cout << "Deadlines misses: " << task.deadline_misses << std:: endl;
    std::cout << std::endl;
}
