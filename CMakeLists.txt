CMAKE_MINIMUM_REQUIRED(VERSION 3.28)

project(DistributedAvionics)

set(CMAKE_CXX_STANDARD 23)

#if(MSVC)
#    add_compile_options(/W4 /permissive-)
#else()
#    add_compile_options(-Wall -Wextra -Wpedantic)
#endif()

add_executable(main
        include/clock.h

        src/clock.cpp
        moduleMains/main.cpp
)

add_executable(mod2_1
        include/clock.h
        include/task.h
        include/scheduler.h
        include/virtual_clock.h


        src/virtual_clock.cpp
        src/clock.cpp
        src/scheduler.cpp
        moduleMains/mod2_1.cpp
)

add_executable(mod2_2
        include/clock.h
        include/task.h
        include/scheduler.h
        include/virtual_clock.h


        src/virtual_clock.cpp
        src/clock.cpp
        src/scheduler.cpp
        moduleMains/mod2_2.cpp
)

add_executable(mod3_1

        include/packet.h
        src/packet.cpp

        include/byte_utils.h
        src/byte_utils.cpp

        moduleMains/mod3_1.cpp
)

add_executable(mod3_2

        include/byte_utils.h

        src/byte_utils.cpp

        moduleMains/mod3_2.cpp
)

add_executable(mod3_3
        include/virtual_uart.h
        include/packet.h
        include/byte_utils.h
        include/ring_buffer.h

        src/virtual_uart.cpp
        src/packet.cpp
        src/byte_utils.cpp
        src/ring_buffer.cpp

        moduleMains/mod3_3.cpp
)