//
// Created by elder on 12/24/2026.
//

#ifndef DISTRIBUTEDAVIONICS_PACKET_H
#define DISTRIBUTEDAVIONICS_PACKET_H

#include <cstdint>
#include <iostream>
#include <vector>

struct packet_t {
    int16_t start;
    int16_t message_type;
    int16_t payload_length;
    std::vector<int16_t> payload_bytes;

    packet_t();
};

std::vector<int16_t> serialization(packet_t &packet);

#endif //DISTRIBUTEDAVIONICS_PACKET_H