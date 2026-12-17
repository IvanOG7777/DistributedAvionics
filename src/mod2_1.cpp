//
// Created by Ivan on 12/15/2026.
//

#include <iostream>

#include "../include/scheduler.h"
#include "../include/task.h"


void sensor_task() {
    std:: cout << "Sensor task executed" << std:: endl;
}

void communication_task() {
    std:: cout << "Communication task executed" << std:: endl;
}
void battery_task() {
    std:: cout << "Battery task executed" << std:: endl;
}

int main() {

    Scheduler scheduler(1);

    task_t sensor(
        1,
        "sensor",
        1,
        std::chrono::microseconds(10),
        std::chrono::microseconds(5),
        std::chrono::microseconds(0)
        );

    scheduler.register_task(sensor, sensor_task);

    scheduler.run(std:: chrono::milliseconds(5));

    scheduler.generate_report(sensor);


    return 0;
}