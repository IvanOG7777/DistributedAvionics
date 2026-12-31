//
// Created by elder on 12/29/2026.
//

#include <iostream>
#include "../include/ring_buffer.h"

RingBuffer::RingBuffer() {
    head = 0;
    tail = 0;
    count = 0;
    buffer_size = 8;
}


bool RingBuffer::push(uint8_t byte) {
    if (count == buffer_size) {
        return false;
    }


    buffer[head] = byte;
    head = (head + 1) % buffer_size;
    count++;

    return true;
}

bool RingBuffer::pop(uint8_t &byte) {
    if (count == 0) {
        return false;
    }

    auto value = buffer[tail];
    tail = (tail + 1) % buffer_size;
    count--;
    byte = value;

    return true;
}

bool RingBuffer::peek(uint8_t &byte) {
    if (count == 0) {
        return false;
    }

    auto value = buffer[tail];
    byte = value;

    return true;
}

bool RingBuffer::is_empty() const {
    return count == 0;
}

bool RingBuffer::is_full() const {
    return count == buffer_size;
}

int RingBuffer::size() const {
    return buffer_size - count;
}

int RingBuffer::capacity() const {
    return buffer_size;
}

void RingBuffer::clear() {
    head = 0;
    tail = 0;
    count = 0;
}

void RingBuffer::print_buffer() {
    for (int i = 0; i < count; i++) {
        std:: cout << (int)buffer[i] << " ";
    }
    std:: cout << std:: endl;
}
