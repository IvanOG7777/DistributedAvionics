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
    PACKET_ERROR
};

enum Packet_FSM_State {
    IN_PROGRESS,
    COMPLETE,
    INVALID,
    FSM_ERROR
};

struct Packet_Result {
    packet_state state = WAIT_START;
    Packet_FSM_State fsm_state = IN_PROGRESS;
};

struct packet_t {
    // one byte values
    uint8_t payload_index;
    uint8_t start;
    uint8_t message_type;
    uint8_t payload_length;
    uint8_t payload_bytes[16] = {}; // array of 16 one byte values
    packet_state state;
    Packet_FSM_State fsm_state;

    Packet_Result packet_result;

    packet_t();
};

std::vector<uint8_t> serialization(packet_t &packet);
packet_t deserialization(std::vector<uint8_t> &serialized);
Packet_Result stream_packet(uint8_t &sent_byte, packet_t &packet);

void print_packet(packet_t &packet);

#endif //DISTRIBUTEDAVIONICS_PACKET_H