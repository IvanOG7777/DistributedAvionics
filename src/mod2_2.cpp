//
// Created by elder on 12/19/2026.
//

#include <iostream>

#include "../include/scheduler.h"
#include  "../include/task.h"

Task_Result sensor_task(task_t &task) {
    if (task.job_active == false) return task.task_result;
    if (task.job_active) task.fsm_state = SEND_REQUEST;

    task.task_result.status = COMPLETED;
    task.task_result.execution_duration = std::chrono::microseconds(2000);
    task.task_result.wait_duration = std::chrono::microseconds(0);

    task.accumulated_cpu_execution += task.task_result.execution_duration;
    task.accumulated_blocked_time += task.task_result.wait_duration;

    return task.task_result;
}

Task_Result communication_task(task_t &task) {
    if (task.job_active == false) return task.task_result;
    if (task.job_active && task.fsm_state == FSM_WAITING_RELEASE) task.fsm_state = SEND_REQUEST;

    if (task.fsm_state == SEND_REQUEST) {

        task.fsm_state = WAIT_RESPONSE;

        std:: cout << "Sending Communication Request" << std:: endl;

        task.task_result.status = BLOCKED;
        task.task_result.execution_duration = std::chrono::microseconds(2000);
        task.task_result.wait_duration = std::chrono::microseconds(25000);

        task.accumulated_cpu_execution += task.task_result.execution_duration;
        task.accumulated_blocked_time += task.task_result.wait_duration;

        return task.task_result;
    }

    if (task.fsm_state == WAIT_RESPONSE) {

        task.fsm_state = PROCESS_RESPONSE;

        std:: cout << "Communication task has executed" << std:: endl;

        task.task_result.status = COMPLETED;
        task.task_result.execution_duration = std::chrono::microseconds(3000);
        task.task_result.wait_duration = std::chrono::microseconds(0);

        task.accumulated_cpu_execution += task.task_result.execution_duration;

        return task.task_result;
    }

    return task.task_result;
}

int main() {

    Scheduler scheduler(2);
    task_t sensor (
        1,
        "sensor",
        1,
        std::chrono::microseconds(10000),
        std::chrono::microseconds(10000),
        std::chrono::microseconds(0)
        );

    task_t communication (
        2,
        "communication",
        1,
        std:: chrono::microseconds(50000),
        std:: chrono::microseconds(50000),
        std::chrono::microseconds(0)
        );

    scheduler.register_task(sensor, sensor_task);
    scheduler.register_task(communication, communication_task);

    scheduler.run_simulation(std::chrono::microseconds(50000));

    std:: cout << std:: endl;
    Scheduler::generate_report(sensor);
    std:: cout << std:: endl;
    Scheduler::generate_report(communication);


    return 0;
}