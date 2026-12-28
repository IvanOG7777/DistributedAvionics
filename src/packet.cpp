//
// Created by elder on 12/24/2026.
//

#include "../include/packet.h"
#include "../include/byte_utils.h"

#include <cassert>

Packet::Packet() {
    start = 0xAA;
    message_type = 0x00;
    payload_length = 0x00;
    payload_index = 0;
    checksum_value = 0x00;
    state = WAIT_START;
}

std::vector<uint8_t> serialization(Packet &packet) {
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

    serialized.reserve(packet.payload_length + 4);
    serialized.emplace_back(packet.start);
    serialized.emplace_back(packet.message_type);
    serialized.emplace_back(packet.payload_length);

    for (int i = 0; i < packet.payload_length; i++) {
        serialized.emplace_back(packet.payload_bytes[i]);
    }

    auto checksum = checksum_additive(serialized);
    serialized.emplace_back(checksum);

    return serialized;
}

Packet deserialization(std::vector<uint8_t> &serialized) {

    // checks if valid header bytes
    if (serialized.size() < 3) {
        std:: cout << "Not enough bytes in header" << std:: endl;
        exit(EXIT_FAILURE);
    }

    // checks if first value is correct start byte
    if (serialized[0] != 0xAA) {
        std:: cerr << "Serialized starting byte isn't 0xAA" << std:: endl;
        exit(EXIT_FAILURE);
    }

    // checks if correct message byte
    if (serialized[1] < 0x01 || serialized[1] > 0x05) {
        std:: cerr << "Serialized message byte byte is too small or too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    // checks if length byte is less than 16;
    if (serialized[2] > 0x10) {
        std:: cerr << "Payload length byte is too big" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (serialized.size() != 3 + serialized[2]) {
        std:: cerr << "Packet length and payload values dont match" << std:: endl;
        exit(EXIT_FAILURE);
    }

    Packet reconstructed;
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

packet_result stream_packet(uint8_t &sent_byte, Packet &packet) {
    packet_result result{};

    if (packet.state == PACKET_COMPLETE) {
        packet.payload_index = 0;
        packet.start = 0xAA;
        packet.message_type = 0x00;
        packet.payload_length = 0x00;
        packet.state = WAIT_START;
    }

        switch (packet.state) {
            case WAIT_START:
                if (sent_byte != 0xAA) {
                    result.fsm_state = INVALID; // send out invalid
                    packet.state = WAIT_START; // reset
                    break;
                }

                packet.start = sent_byte;
                packet.state = READ_TYPE;
                break;

            case READ_TYPE:

                if (sent_byte < 0x01 || sent_byte > 0x05) {
                    result.fsm_state = INVALID; // send out invalid
                    packet.state = WAIT_START; // reset
                    break;
                }

                packet.message_type = sent_byte;
                packet.state = READ_LENGTH;

                break;

            case READ_LENGTH:
                if (sent_byte > 0x10) {
                    result.fsm_state = INVALID;
                    packet.state = WAIT_START;
                    break;
                }

                // 0 byte length for a packet
                if (sent_byte == 0x00) {
                    packet.payload_length = sent_byte;
                    result.fsm_state = IN_PROGRESS;
                    packet.state = CHECK_SUM;
                    break;
                }

                // non 0 length
                packet.payload_length = sent_byte;
                packet.state = READ_PAYLOAD;
                break;

            case READ_PAYLOAD:
                if (packet.payload_index < packet.payload_length) {
                    packet.payload_bytes[packet.payload_index++] = sent_byte;
                    if (packet.payload_index == packet.payload_length) {
                        result.fsm_state = IN_PROGRESS;
                        packet.state = CHECK_SUM;
                        break;
                    }
                } else {
                    result.fsm_state = INVALID;
                    packet.state = WAIT_START;
                    packet.payload_index = 0;
                }
                break;
        case CHECK_SUM:
                std::vector<uint8_t> current_bytes;
                current_bytes.reserve(3 + packet.payload_length);
                current_bytes.emplace_back(packet.start);
                current_bytes.emplace_back(packet.message_type);
                current_bytes.emplace_back(packet.payload_length);
                for (int i = 0; i < packet.payload_length; i++) {
                    current_bytes.emplace_back(packet.payload_bytes[i]);
                }
                auto checksum = checksum_additive(current_bytes);
                if (checksum != sent_byte) {
                    result.fsm_state = INVALID;
                    packet.state = WAIT_START;
                    break;
                }
                packet.checksum_value = checksum;
                result.fsm_state = COMPLETE;
                packet.state = PACKET_COMPLETE;
                break;
            // default: result.fsm_state = FSM_ERROR;
        }


    return result;
}

void print_packet(Packet &packet) {
    std:: cout << "Start byte: " << (int)packet.start << std:: endl;
    std:: cout << "Message byte: " << (int)packet.message_type << std::endl;
    std:: cout << "Payload length: " << (int)packet.payload_length << std:: endl;
    std:: cout << "Payload bytes: ";

    for (int i = 0; i < packet.payload_length; i++) {
        std:: cout << (int)packet.payload_bytes[i] << " ";
    }
    std:: cout << std:: endl;
}
