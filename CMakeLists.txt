CMAKE_MINIMUM_REQUIRED(VERSION 3.28)

project(DistributedAvionics)

set(CMAKE_CXX_STANDARD 23)

add_executable(main
        include/clock.h

        src/clock.cpp
        src/main.cpp
)