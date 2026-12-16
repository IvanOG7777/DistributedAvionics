//
// Created by Ivan on 12/15/2026.
//

#include <iostream>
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

    task_t sensor;
    task_t communication;
    task_t battery;

    sensor.task_name = "sensor";
    sensor.task_id = 101;
    sensor.period = std::chrono::microseconds(10000);
    sensor.relative_deadline = std::chrono::microseconds(10000);
    sensor.priority = 1;

    communication.task_name = "communication";
    communication.task_id = 102;
    communication.period = std::chrono::microseconds(50000);
    communication.relative_deadline = std::chrono::microseconds(50000);
    communication.priority = 2;

    battery.task_name = "battery";
    battery.task_id = 103;
    battery.period = std::chrono::microseconds(100000);
    battery.relative_deadline = std::chrono::microseconds(100000);
    battery.priority = 2;


    sensor.functional_function_pointer = sensor_task;
    sensor.func_pointer_c_style = sensor_task;

    communication.functional_function_pointer = communication_task;
    battery.functional_function_pointer = battery_task;

    sensor.functional_function_pointer();
    sensor.func_pointer_c_style();

    communication.functional_function_pointer();
    battery.functional_function_pointer();




    return 0;
}