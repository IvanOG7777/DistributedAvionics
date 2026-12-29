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

    std::vector<uint8_t> bytes_to_crc;
    bytes_to_crc.reserve(serialized[2] + 2);
    for (size_t i = 1; i < serialized.size(); i++) {
        bytes_to_crc.emplace_back(serialized[i]);
    }

    auto checksum = crc_8(bytes_to_crc);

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

    if (serialized.size() != size_t(4 + serialized[2])) {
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

    std::vector<uint8_t> bytes_to_crc;
    bytes_to_crc.reserve(serialized[2] + 2);
    for (size_t i = 1; i < serialized.size() - 1; i++) {
        bytes_to_crc.emplace_back(serialized[i]);
    }

    auto checksum_value = crc_8(bytes_to_crc);
    if (checksum_value != serialized.back()) {
        std:: cerr << "Passed check sum value doesn't not equal crc_8 value" << std:: endl;
        exit(EXIT_FAILURE);
    }

    reconstructed.checksum_value = serialized.back();

    return reconstructed;
}

void reset_packet(Packet &packet) {
    packet.payload_index = 0;
    packet.start = 0xAA;
    packet.message_type = 0x00;
    packet.payload_length = 0x00;
    packet.checksum_value = 0x00;
    packet.state = WAIT_START;
}

packet_result stream_packet(uint8_t &sent_byte, Packet &packet) {
    packet_result result{};

    if (packet.state == PACKET_COMPLETE) {
        reset_packet(packet);
    }

        switch (packet.state) {
            case WAIT_START:
                // not byte 0xAA
                if (sent_byte != 0xAA) {
                    result.fsm_state = INVALID; // send out invalid
                    reset_packet(packet);
                    break;
                }

                packet.start = sent_byte;
                packet.state = READ_TYPE;
                break;

            case READ_TYPE:

                // range of message check
                if (sent_byte < 0x01 || sent_byte > 0x05) {
                    result.fsm_state = INVALID; // send out invalid
                    reset_packet(packet);
                    break;
                }

                packet.message_type = sent_byte;
                packet.state = READ_LENGTH;

                break;

            case READ_LENGTH:
                // Bigger than expected length
                if (sent_byte > 0x10) {
                    result.fsm_state = INVALID;
                    reset_packet(packet);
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
                    reset_packet(packet);
                    packet.payload_index = 0;
                }
                break;
        case CHECK_SUM: {
            std::vector<uint8_t> current_bytes;

            // reserve vector size and add type and length bytes
            current_bytes.reserve(2 + packet.payload_length);
            current_bytes.emplace_back(packet.message_type);
            current_bytes.emplace_back(packet.payload_length);

            // add the payload bytes to vector
            for (int i = 0; i < packet.payload_length; i++) {
                current_bytes.emplace_back(packet.payload_bytes[i]);
            }

            uint8_t checksum = crc_8(current_bytes);
            if (checksum != sent_byte) {
                result.fsm_state = INVALID;
                reset_packet(packet);
                break;
            }

            packet.checksum_value = checksum;
            result.fsm_state = COMPLETE;
            packet.state = PACKET_COMPLETE;
            break;
        }
            default: result.fsm_state = FSM_ERROR; reset_packet(packet);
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
