//
// Created by Ivan on 12/15/2026.
//

#pragma once

#include <vector>
#include <algorithm>
#include "../include/clock.h"
#include "../include/task.h"
#include "../include/virtual_clock.h"

class Scheduler {
private:
    int total_tasks;
    Clock clock;
    Virtual_Clock virtual_clock;
    std::vector<task_t *> tasks;

public:

    Scheduler(int task_count);

    void register_task(task_t& task, Task_Result (*function_pointer)(task_t &task));

    void run(std:: chrono::microseconds run_time);
    void run_simulation(std::chrono::microseconds run_time);

    void execute_task(std::chrono::microseconds now);
    void execute_task_simulation(std::chrono::microseconds now, std::chrono::microseconds run_time);

    void update_task(task_t *task);
    static void generate_report(task_t &task);

    static void measure_performance(task_t *task, std:: chrono::microseconds start, std::chrono::microseconds end);
    void log_states(task_t *task, Scheduler_State new_state);

    task_t *find_ready(std:: chrono::microseconds now);
    std:: chrono::microseconds find_earliest_release();
    std:: chrono::microseconds get_timestamp();
};