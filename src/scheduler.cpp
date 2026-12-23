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
void Scheduler::register_task(task_t& task, Task_Result (*function_pointer)(task_t &task)) {

    if (task.period <= std::chrono::microseconds(0)) {
        std:: cerr << "Invalid period for task: " << task.task_name << std:: endl;
        return;
    }

    if (function_pointer == nullptr) {
        std:: cerr << "Function pointer is nullptr for task: " << task.task_name << std:: endl;
        return;
    }

    if (task.task_id < 0) {
        std:: cerr << "Task id < 0 for task: " << task.task_name << std:: endl;
        return;
    }

    for (auto &task_ : tasks) {
        if (task_->task_id == task.task_id) {
            std:: cerr << "Task already registered" << std:: endl;
            return;
        }
    }

    task.function_pointer = function_pointer;
    task.fsm_state = FSM_WAITING_RELEASE;
    task.scheduler_state = SCHEDULER_WAITING_RELEASE;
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

// Gets ready task and executes its function
void Scheduler::execute_task(std::chrono::microseconds now) {
    task_t *task = find_ready(now); // find task

    if (task == nullptr) return;
    if (task->task_id < 0) return;

    log_states(task, READY);
    auto start = clock.get_elapsed_microseconds();
    log_states(task, RUNNING);
    task->function_pointer(*task); // call its function
    log_states(task, COMPLETED);
    auto end = clock.get_elapsed_microseconds();

    log_states(task,SCHEDULER_WAITING_RELEASE);

    measure_performance(task, start, end);

    update_task(task); // update variables
}

void Scheduler::execute_task_simulation(std::chrono::microseconds now, std::chrono::microseconds run_time) {
    task_t *task = find_ready(now);

    // in case no task is ready advance to the smallest task release time
    if (task == nullptr) {
        auto target = std::min(find_earliest_release(), run_time);
        auto advance_by = target - virtual_clock.get_timestamp();
        virtual_clock.advance(advance_by);
        return;
    }

    if (task->scheduler_state == READY && task->job_active == false) {
        auto start = virtual_clock.get_timestamp();
        task->job_active = true;

        task->first_start_time = start;
        log_states(task, RUNNING);

        auto task_result = task->function_pointer(*task);

        task->scheduler_state = task_result.status;
        virtual_clock.advance(task->task_result.execution_duration);
        task->wake_up_time = virtual_clock.get_timestamp() + task_result.wait_duration;
        task->accumulated_cpu_execution += task->task_result.execution_duration;
        task->accumulated_blocked_time += task->task_result.wait_duration;
    }

    if (task->task_result.status == BLOCKED && virtual_clock.get_timestamp() >= task->wake_up_time) {
        auto task_result = task->function_pointer(*task);
        virtual_clock.advance(task->task_result.execution_duration);
        task->scheduler_state = task_result.status;
        task->wake_up_time = virtual_clock.get_timestamp() + task_result.wait_duration;
        task->accumulated_cpu_execution += task->task_result.execution_duration;
        task->accumulated_blocked_time += task->task_result.wait_duration;
    }

    if (task->task_result.status == COMPLETED) {
        auto end = virtual_clock.get_timestamp();
        measure_performance(task, task->first_start_time, end);
        log_states(task, COMPLETED);
        update_task(task);
        return;
    }
}

// Updates tasks times after execution
void Scheduler::update_task(task_t *task) {

    task->next_release += task->period;
    task->absolute_deadline = task->next_release + task->relative_deadline;
    task->total_executions++;
    task->job_active = false;

    task->wake_up_time = std::chrono::microseconds(0);
    task->accumulated_cpu_execution = std::chrono::microseconds(0);
    task->accumulated_blocked_time = std::chrono::microseconds(0);
    task->accumulated_ready_time = std::chrono::microseconds(0);

    task->scheduler_state = SCHEDULER_WAITING_RELEASE;
    task->fsm_state = FSM_WAITING_RELEASE;

    task->task_result.status = SCHEDULER_WAITING_RELEASE;
    task->task_result.execution_duration = std::chrono::microseconds(0);
    task->task_result.wait_duration = std::chrono::microseconds(0);
}

void Scheduler::generate_report(task_t& task) {

    std:: chrono::microseconds max_latency = std::chrono::microseconds(0);
    std:: chrono::microseconds average_latency = std::chrono::microseconds(0);

    std:: chrono::microseconds max_execution = std::chrono::microseconds(0);
    std:: chrono::microseconds average_execution = std::chrono::microseconds(0);

    std:: chrono::microseconds max_deadline_miss = std::chrono::microseconds(0);
    std:: chrono::microseconds average_deadline_miss = std::chrono::microseconds(0);

    std:: chrono::microseconds max_response_time = std::chrono::microseconds(0);
    std:: chrono::microseconds average_response_time = std::chrono::microseconds(0);

    std:: chrono::microseconds max_blocked_time = std::chrono::microseconds(0);
    std:: chrono::microseconds average_blocked_time = std::chrono::microseconds(0);
    std:: chrono::microseconds total_block_time = std::chrono::microseconds(0);

    for (int i = 0; i < task.total_executions; i++) {
        if (task.record.deadline_miss_durations[i] >= max_deadline_miss) {
            max_deadline_miss = task.record.deadline_miss_durations[i];
        }
        if (task.record.latencies[i] > max_latency) {
            max_latency = task.record.latencies[i];
        }
        if (task.record.execution_times[i] > max_execution) {
            max_execution = task.record.execution_times[i];
        }
        if (task.record.response_times[i] > max_response_time) {
            max_response_time = task.record.response_times[i];
        }
        if (task.record.blocked_times[i] > max_blocked_time) {
            max_blocked_time = task.record.blocked_times[i];
        }

        average_latency += task.record.latencies[i];
        average_execution += task.record.execution_times[i];
        average_deadline_miss += task.record.deadline_miss_durations[i];
        average_response_time += task.record.response_times[i];
        average_blocked_time += task.record.blocked_times[i];

        total_block_time += task.record.blocked_times[i];
    }

    if (task.total_executions > 0) {
        average_latency /= task.total_executions;
        average_execution /= task.total_executions;
        average_deadline_miss /= task.total_executions;
        average_response_time /= task.total_executions;
        average_blocked_time /= task.total_executions;
    }

    std::cout << "Id: " << task.task_id << std::endl;
    std::cout << "Name: " << task.task_name << std::endl;
    std::cout << "Period: " << task.period << std::endl;
    std::cout << std:: endl;

    std::cout << "Release time: " << task.next_release << std::endl;
    std::cout << "Relative deadline: " << task.relative_deadline << std::endl;
    std::cout << "Total executions: " << task.total_executions << std::endl;
    std::cout << std:: endl;

    std:: cout << "Max latency time: " << max_latency << std:: endl;
    std:: cout << "Average latency time: " << average_latency << std:: endl;
    std:: cout << std:: endl;

    std:: cout << "Max execution time: " << max_execution << std:: endl;
    std:: cout << "Average execution time: " << average_execution << std:: endl;
    std:: cout << std:: endl;

    std:: cout << "Max response time: " << max_response_time << std:: endl;
    std:: cout << "Average response time: " << average_response_time << std:: endl;
    std:: cout << std:: endl;

    std:: cout << "Max blocked time: " << max_blocked_time << std:: endl;
    std:: cout << "Average blocked time: " << average_blocked_time << std:: endl;
    std:: cout << "Total blocked time: " << total_block_time << std:: endl;

    std:: cout << "Deadline miss count: " << task.deadline_misses << std:: endl;
    std:: cout << "Max deadline time: " << max_deadline_miss << std:: endl;
    std:: cout << "Average deadline time: " << average_deadline_miss << std:: endl;
    std::cout << std::endl;
}

void Scheduler::measure_performance(task_t *task, std:: chrono::microseconds start, std::chrono::microseconds end) {

    auto response_time = end - task->next_release;
    auto latency = start - task->next_release;
    auto execution_time = task->accumulated_cpu_execution;

    task->record.release_times.emplace_back(task->next_release);
    task->record.start_times.emplace_back(start);
    task->record.end_times.emplace_back(end);
    task->record.latencies.emplace_back(latency);
    task->record.response_times.emplace_back(response_time);
    task->record.execution_times.emplace_back(execution_time);
    task->record.blocked_times.emplace_back(task->accumulated_blocked_time);

    if (end > task->absolute_deadline) {
        std:: chrono::microseconds overdue = end - task->absolute_deadline;
        task->record.deadline_miss_durations.emplace_back(overdue);
        task->deadline_misses++;
    } else {
        task->record.deadline_miss_durations.emplace_back(std:: chrono::microseconds(0));
    }
}

void Scheduler::log_states(task_t *task, Scheduler_State new_state) {
    task->scheduler_state = new_state;
    const char *state_name;
    switch (task->scheduler_state) {
        case SCHEDULER_WAITING_RELEASE:
            state_name = "WAITING_RELEASE";
            break;
        case READY:
            state_name = "READY";
            break;
        case RUNNING:
            state_name = "RUNNING";
            break;
        case BLOCKED:
            state_name = "BLOCKED";
            break;
        case YIELDED:
            state_name = "YIELDED";
            break;
        case SLEEPING:
            state_name = "SLEEPING";
            break;
        case COMPLETED:
            state_name = "COMPLETED";
            break;
        default:
            state_name = "STATE_ERROR";
            break;
    }
    std:: cout << "[" << virtual_clock.get_timestamp() << "]" << " " << task->task_name << ": " << state_name << std:: endl;
}

// Find a ready task in tasks vector, returns nullptr if none are ready
task_t* Scheduler::find_ready(std::chrono::microseconds now) {

    for (task_t *task : tasks) {
        if (task->task_result.status == RUNNING) continue;
        if (task->task_result.status == COMPLETED) continue;
        if (
            (now >= task->next_release && task->task_result.status == SCHEDULER_WAITING_RELEASE) ||
            (now >= task->wake_up_time && task->task_result.status == BLOCKED) ||
            (now >= task->wake_up_time && task->task_result.status == SLEEPING)
            ) {
            task->scheduler_state = READY;
            return task;
        }
    }

    return nullptr;
}

std::chrono::microseconds Scheduler::find_earliest_release() {
    std::chrono::microseconds smallest_release = std::chrono::microseconds::max();

    for (auto &task : tasks) {
        if (task->task_result.status == SCHEDULER_WAITING_RELEASE) {
            if (task->next_release < smallest_release) {
                smallest_release = task->next_release;
            }
        }

        if (task->task_result.status == BLOCKED || task->task_result.status == SLEEPING) {
            if (task->wake_up_time > std::chrono::microseconds(0) && task->wake_up_time < smallest_release) {
                smallest_release = task->wake_up_time;
            }
        }
    }

    return smallest_release;
}


std::chrono::microseconds Scheduler::get_timestamp() {
    return virtual_clock.get_timestamp();
}

