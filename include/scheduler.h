//
// Created by Ivan on 12/15/2026.
//

#pragma once

#include <vector>
#include "../include/clock.h"
#include "../include/task.h"

class Scheduler {
private:
    int total_tasks;
    Clock clock;
    std::vector<task_t *> tasks;

public:

    Scheduler(int task_count);

    void register_task(task_t &task, void (*function_pointer)());

    void run(std:: chrono::microseconds run_time);

    void execute_task();

    task_t *find_ready();

    void update_task(task_t *task);

    void generate_report(task_t &task);
};