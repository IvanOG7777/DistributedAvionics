//
// Created by elder on 12/19/2026.
//

#include <iostream>

#include "../include/scheduler.h"
#include  "../include/task.h"

void sensor_task() {
    std:: cout << "Sensor task executed" << std:: endl;
}

void communication_task() {
    std:: cout << "Communication task executed" << std:: endl;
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


    sensor.execution_duration = std::chrono::microseconds(2000); //2ms of simulated execution
    communication.execution_duration = std:: chrono::microseconds(30000);

    scheduler.register_task(sensor, sensor_task);
    scheduler.register_task(communication, communication_task);

    scheduler.run_simulation(std::chrono::microseconds(50000));

    std:: cout << std:: endl;
    scheduler.generate_report(sensor);
    std:: cout << std:: endl;
    scheduler.generate_report(communication);


    return 0;
}