//
// Created by Ivan on 12/15/2026.
//

#include <iostream>

#include "../include/scheduler.h"
#include "../include/task.h"
#include "../include/virtual_clock.h"


void sensor_task() {
    Clock clock;
    clock.reset();
    // while (clock.get_elapsed_microseconds() < std::chrono::microseconds(9700)){}
    std:: cout << "Sensor task executed" << std:: endl;
}

void communication_task() {
    std:: cout << "Communication task executed" << std:: endl;
}

void battery_task() {
    std:: cout << "Battery task executed" << std:: endl;
}

void temperature_task() {
    std:: cout << "Temperature task executed" << std:: endl;
}

int main() {

    Scheduler scheduler(3);

    task_t sensor(
        1,
        "sensor",
        1,
        std::chrono::microseconds(10000),
        std::chrono::microseconds(10000),
        std::chrono::microseconds(0)
        );

    task_t communication(
        2,
        "communication",
        2,
        std:: chrono::microseconds(15000),
        std:: chrono::microseconds(50000),
        std:: chrono::microseconds(0)
        );

    task_t battery(
       3,
       "battery",
       3,
       std:: chrono::microseconds(20000),
       std:: chrono::microseconds(100000),
       std:: chrono::microseconds(0)
       );

    task_t temperature(
        4,
        "temperature",
        4,
        std::chrono::microseconds(25000),
        std::chrono::microseconds(15000),
        std::chrono::microseconds(0)
        );

    sensor.execution_duration = std::chrono::microseconds(2000);
    communication.execution_duration = std::chrono::microseconds(4000);
    battery.execution_duration = std::chrono::microseconds(6000);
    temperature.execution_duration = std::chrono::microseconds(3000);

    scheduler.register_task(sensor, sensor_task);
    scheduler.register_task(communication, communication_task);
    scheduler.register_task(battery, battery_task);
    scheduler.register_task(temperature, temperature_task);

    scheduler.run_simulation(std::chrono::microseconds(40000));
    std:: cout << std:: endl;
    scheduler.run_simulation(std::chrono::microseconds(40000));

    // scheduler.run(std:: chrono::microseconds(40000));
    std:: cout << std:: endl;


    scheduler.generate_report(sensor);
    std:: cout << std:: endl;
    scheduler.generate_report(communication);
    std:: cout << std:: endl;
    scheduler.generate_report(battery);
    std:: cout << std:: endl;
    scheduler.generate_report(temperature);


    return 0;
}