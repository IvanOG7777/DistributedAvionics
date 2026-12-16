//
// Created by Ivan on 12/15/2026.
//
#include <iostream>
#include <assert.h>

#include "../include/scheduler.h"

Scheduler::Scheduler(int task_count) {
    total_tasks = task_count;
    clock = {};
    tasks.reserve(task_count);
}

void Scheduler::register_task(task_t& task, void (*function_pointer)()) {
    if (tasks.size() >= total_tasks) {
        total_tasks *= 2;
        tasks.reserve(total_tasks);
    }
    task.func_pointer_c_style = function_pointer;
    tasks.emplace_back(&task);
}

void Scheduler::run_task() {
    task_t& task = find_ready();

    task.func_pointer_c_style();
}

void Scheduler::update_task(task_t& task) {
}


task_t& Scheduler::find_ready() {
    for (size_t i = 0; i < tasks.size(); i++) {
        if (clock.get_elapsed_microseconds() >= tasks[i]->next_release) {
            return *tasks[i];
        }
    }
}


void Scheduler::generate_report(task_t& task) {
    std::cout << "Id: " << task.task_id << std::endl;
    std::cout << "Name: " << task.task_name << std::endl;
    std::cout << "Period: " << task.period << std::endl;
    std::cout << "Relative Deadline: " << task.relative_deadline << std::endl;
    std::cout << "Next Releasee: " << task.next_release << std::endl;
    std::cout << "Total Executions: " << task.total_executions << std::endl;
    std::cout << std::endl;
}
