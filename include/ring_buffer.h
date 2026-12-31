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
    uint8_t buffer[8]{};

public:

    RingBuffer();

    void push(uint8_t byte);
    uint8_t pop();
    uint8_t peek();
    bool is_empty() const;
    bool is_full() const;
    int size() const;
    int capacity() const;
    void clear();

    void print_buffer();
};

#endif //DISTRIBUTEDAVIONICS_VIRTUAL_BUFFER_H