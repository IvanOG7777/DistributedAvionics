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


void RingBuffer::push(uint8_t byte) {
    if (count == buffer_size) {
        std:: cout << "Buffer full" << std:: endl;
        return;
    }


    buffer[head] = byte;
    head = (head + 1) % buffer_size;
    count++;
}

uint8_t RingBuffer::pop() {
    if (count == 0) {
        std:: cout << "Buffer is empty" << std:: endl;
        return -1;
    }

    auto value = buffer[tail];
    tail = (tail + 1) % buffer_size;
    count--;

    return value;
}

uint8_t RingBuffer::peek() {
    if (count == 0) {
        std:: cout << "Buffer is empty" << std:: endl;
        return -1;
    }

    return buffer[tail];
}

bool RingBuffer::is_empty() const {
    return count == 0;
}

bool RingBuffer::is_full() const {
    return count == buffer_size;
}

int RingBuffer::size() const {
    return buffer_size;
}

int RingBuffer::capacity() const {
    return buffer_size - count;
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
