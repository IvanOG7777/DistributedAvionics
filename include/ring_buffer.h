//
// Created by elder on 12/29/2026.
//

#ifndef DISTRIBUTEDAVIONICS_VIRTUAL_BUFFER_H
#define DISTRIBUTEDAVIONICS_VIRTUAL_BUFFER_H
#include <cstdint>

class RingBuffer {
private:
    int head;
    int tail;
    int count;
    int buffer_size;
    uint8_t buffer[32]{};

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