//
// Created by elder on 12/19/2026.
//

#include <iostream>

#include "../include/scheduler.h"
#include  "../include/task.h"

void sensor_task() {
    std:: cout << "Sensor task executed" << std:: endl;
}

int main() {

    Scheduler scheduler(1);
    task_t sensor (
        1,
        "sensor",
        1,
        std::chrono::microseconds(10000),
        std::chrono::microseconds(1000),
        std::chrono::microseconds(0)
        );
    sensor.execution_duration = std::chrono::microseconds(2000);

    scheduler.register_task(sensor, sensor_task);

    scheduler.run_simulation(std::chrono::microseconds(12000));


    return 0;
}