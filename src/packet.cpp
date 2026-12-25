//
// Created by elder on 12/24/2026.
//

#include "../include/packet.h"

#include <cassert>

packet_t::packet_t() {
    payload_index = 0;
    start = 0xAA;
    message_type = 0x00;
    payload_length = 0x00;
    state = WAIT_START;
    fsm_state = IN_PROGRESS;
    packet_result = {};
}

std::vector<uint8_t> serialization(packet_t &packet) {
    if (packet.start != 0xAA) {
        std:: cerr << "Invalid start byte" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (packet.message_type < 0x01 || packet.message_type > 0x05) {
        std:: cerr << "Message byte is too small or too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (packet.payload_length > 0x10) {
        std:: cerr << "Payload length is too small or too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    std::vector<uint8_t> serialized;

    serialized.reserve(packet.payload_length + 3);
    serialized.emplace_back(packet.start);
    serialized.emplace_back(packet.message_type);
    serialized.emplace_back(packet.payload_length);

    for (int i = 0; i < packet.payload_length; i++) {
        serialized.emplace_back(packet.payload_bytes[i]);
    }

    return serialized;
}

packet_t deserialization(std::vector<uint8_t> &serialized) {

    if (serialized.size() < 3) {
        std:: cout << "Not enough bytes in header" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (serialized[0] != 0xAA) {
        std:: cerr << "Serialized starting byte isn't 0xAA" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (serialized[1] < 0x01 || serialized[1] > 0x05) {
        std:: cerr << "Serialized message byte byte is too small or too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (serialized[2] > 0x10) {
        std:: cerr << "Payload length byte is too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    packet_t reconstructed;
    reconstructed.start = serialized[0];
    reconstructed.message_type = serialized[1];
    reconstructed.payload_length = serialized[2];

    int payload_index = 0;
    int serialized_payload_index = 3;
    for (size_t i = 0; i < serialized[2]; i++) {
        reconstructed.payload_bytes[payload_index++] = serialized[serialized_payload_index++];
    }

    return reconstructed;
}

Packet_Result stream_packet(uint8_t &sent_byte, packet_t &packet) {

    if (packet.packet_result.fsm_state == IN_PROGRESS) {
        switch (packet.packet_result.state) {
            case WAIT_START:
                if (sent_byte != 0xAA) {
                    packet.packet_result.state = WAIT_START;
                    packet.packet_result.fsm_state = INVALID;
                    return packet.packet_result;
                }
                packet.start = sent_byte;
                packet.packet_result.state = READ_TYPE;
                break;
            case READ_TYPE:
                if (sent_byte < 0x01 || sent_byte > 0x05) {
                    packet.packet_result.state = WAIT_START;
                    packet.packet_result.fsm_state = INVALID;
                    return packet.packet_result;
                }
                packet.message_type = sent_byte;
                packet.packet_result.state = READ_LENGTH;
                packet.packet_result.state = READ_LENGTH;
                break;
            case READ_LENGTH:
                if (sent_byte > 0x10) {
                    packet.packet_result.state = WAIT_START;
                    packet.packet_result.fsm_state = INVALID;
                    return packet.packet_result;
                }
                if (sent_byte == 0x00) {
                    packet.packet_result.state = PACKET_COMPLETE;
                    packet.packet_result.fsm_state = COMPLETE;
                    return packet.packet_result;
                }
                packet.payload_length = sent_byte;
                packet.packet_result.state = READ_PAYLOAD;
                break;
            case READ_PAYLOAD:
                if (packet.payload_index > 15) {
                    packet.packet_result.state = PACKET_ERROR;
                    packet.packet_result.fsm_state = FSM_ERROR;
                    return packet.packet_result;
                }
                packet.payload_bytes[packet.payload_index++] = sent_byte;

                if (packet.payload_index >= packet.payload_length) {
                    packet.packet_result.fsm_state = COMPLETE;
                    packet.packet_result.state = PACKET_COMPLETE;
                    packet.packet_result.state = PACKET_COMPLETE;
                    return packet.packet_result;
                }
                break;
            default:
                packet.packet_result.state = PACKET_ERROR;
                packet.packet_result.fsm_state = FSM_ERROR;
        }
    }

    return packet.packet_result;
}

void print_packet(packet_t &packet) {
    std:: cout << "Start byte: " << (int)packet.start << std:: endl;
    std:: cout << "Message byte: " << (int)packet.message_type << std::endl;
    std:: cout << "Payload length: " << (int)packet.payload_length << std:: endl;
    std:: cout << "Payload bytes: ";

    for (int i = 0; i < packet.payload_length; i++) {
        std:: cout << (int)packet.payload_bytes[i] << " ";
    }
    std:: cout << std:: endl;
}
