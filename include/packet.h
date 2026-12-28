//
// Created by elder on 12/24/2026.
//

#ifndef DISTRIBUTEDAVIONICS_PACKET_H
#define DISTRIBUTEDAVIONICS_PACKET_H

#include <cstdint>
#include <iostream>
#include <vector>

// Allowed messages
enum message {
    SENSOR = 0x01,
    COMMUNICATION = 0x02,
    BATTERY = 0x03,
    TEMPERATURE = 0x04,
    SYSTEM_STATUS = 0x05
};

enum packet_state {
    WAIT_START,
    READ_TYPE,
    READ_LENGTH,
    READ_PAYLOAD,
    PACKET_COMPLETE,
    CHECK_SUM,
};

enum packet_FSM_State {
    IN_PROGRESS,
    COMPLETE,
    INVALID,
    FSM_ERROR,
};

struct packet_result {
    packet_FSM_State fsm_state = IN_PROGRESS;
};

struct Packet {
    // one byte values
    uint8_t start;
    uint8_t message_type;
    uint8_t payload_length;
    uint8_t payload_bytes[16] = {}; // array of 16 one byte values
    uint8_t payload_index;
    uint8_t checksum_value;

    packet_state state;

    Packet();
};

std::vector<uint8_t> serialization(Packet &packet);
Packet deserialization(std::vector<uint8_t> &serialized);
packet_result stream_packet(uint8_t &sent_byte, Packet &packet);

void print_packet(Packet &packet);

#endif //DISTRIBUTEDAVIONICS_PACKET_H