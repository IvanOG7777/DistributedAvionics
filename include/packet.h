//
// Created by elder on 12/24/2026.
//

#ifndef DISTRIBUTEDAVIONICS_PACKET_H
#define DISTRIBUTEDAVIONICS_PACKET_H

#include <cstdint>
#include <iostream>
#include <vector>

struct packet_t {
    uint8_t start;
    int8_t message_type;
    int8_t payload_length;
    int8_t *payload_bytes;

    packet_t();
    ~packet_t();
};

std::vector<int8_t> serialization(packet_t &packet);
packet_t &deserialization(std::vector<int8_t> &serialized);

void print_packet(packet_t &packet);

#endif //DISTRIBUTEDAVIONICS_PACKET_H