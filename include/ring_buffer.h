//
// Created by elder on 12/29/2026.
//

#ifndef DISTRIBUTEDAVIONICS_VIRTUAL_BUFFER_H
#define DISTRIBUTEDAVIONICS_VIRTUAL_BUFFER_H
#include <cstdint>

class RingBuffer {
private:
    static constexpr int buffer_size = 32;
    int head;
    int tail;
    int count;
    uint8_t buffer[buffer_size]{};

public:

    RingBuffer();

    bool push(uint8_t byte);
    bool pop(uint8_t &byte);
    bool peek(uint8_t &byte);
    bool is_empty() const;
    bool is_full() const;
    int size() const;
    int capacity() const;
    void clear();

    void print_buffer();
};

#endif //DISTRIBUTEDAVIONICS_VIRTUAL_BUFFER_H