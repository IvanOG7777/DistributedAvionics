//
// Created by Ivan on 12/15/2026.
//

#pragma once

#include <vector>
#include "../include/clock.h"
#include "../include/task.h"

class Scheduler {
private:
    Clock clock;
    std::vector<task_t> tasks;
};