CMAKE_MINIMUM_REQUIRED(VERSION 3.28)

project(DistributedAvionics)

set(CMAKE_CXX_STANDARD 23)

add_executable(main
        include/clock.h

        src/clock.cpp
        src/main.cpp
)

add_executable(mod2_1
        include/clock.h
        include/task.h
        include/scheduler.h
        include/virtual_clock.h


        src/virtual_clock.cpp
        src/clock.cpp
        src/scheduler.cpp
        src/mod2_1.cpp
)

add_executable(mod2_2
        include/clock.h
        include/task.h
        include/scheduler.h
        include/virtual_clock.h


        src/virtual_clock.cpp
        src/clock.cpp
        src/scheduler.cpp
        src/mod2_2.cpp
)