//
// Created by elder on 12/19/2026.
//

#include <iostream>

#include "../include/scheduler.h"
#include  "../include/task.h"

Task_Result sensor_task(task_t &task) {
    std:: cout << "Sensor task executed" << std:: endl;
    return task.task_result;
}

Task_Result communication_task(task_t &task) {

    if (task.fsm_state == SEND_REQUEST) {
        std:: cout << "Sending request from communication task" << std:: endl;
        task.wake_up_time = std::chrono::microseconds(25000);
        task.execution_duration = std::chrono::microseconds(2000);
        task.fsm_state = WAIT_RESPONSE;
        return task.task_result;
    }

    if (task.fsm_state == WAIT_RESPONSE) {
        task.fsm_state = PROCESS_RESPONSE;
        std:: cout << "Communication task executed" << std:: endl;
        task.execution_duration = std::chrono::microseconds(2000);
        task.fsm_state = WAITING;
        return task.task_result;
    }
}

int main() {

    Scheduler scheduler(1);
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


    // sensor.execution_duration = std::chrono::microseconds(2000);
    communication.current_job_release = std::chrono::microseconds(2000);

    scheduler.register_task(communication, communication_task);
    scheduler.run_simulation(std::chrono::microseconds(50000));
    scheduler.run_simulation(std::chrono::microseconds(50000));

    //
    // scheduler.register_task(sensor, sensor_task);
    // scheduler.register_task(communication, communication_task);
    //
    // scheduler.run_simulation(std::chrono::microseconds(50000));
    //
    // std:: cout << std:: endl;
    // scheduler.generate_report(sensor);
    // std:: cout << std:: endl;
    // scheduler.generate_report(communication);


    return 0;
}