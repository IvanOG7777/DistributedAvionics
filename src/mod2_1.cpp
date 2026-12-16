//
// Created by Ivan on 12/15/2026.
//

#include <iostream>
#include "../include/task.h"

void print_task_details(task_t &task) {
    std:: cout << "Id: " << task.task_id << std:: endl;
    std:: cout << "Name: " << task.task_name << std:: endl;
    std:: cout << "Period: " << task.period << std:: endl;
    std:: cout << "Relative Deadline: " << task.relative_deadline << std:: endl;
    std:: cout << "Next Releasee: " << task.next_release << std:: endl;
    std:: cout << "Total Executions: " << task.total_executions << std:: endl;
    std:: cout << std:: endl;
}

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

    print_task_details(sensor);
    print_task_details(communication);
    print_task_details(battery);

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