#pragma once
#include <cstdint>

struct Packet {
    uint8_t setup;
    uint16_t data;
    uint8_t crc;
};

enum MsgType {
    REQ  = 0,
    ERR  = 1,
    DATA = 2,
    ACK  = 3
};

inline uint8_t get_msg_type(const Packet& msg) {
    return (msg.setup >> 6) & 0x03;
}

inline uint8_t get_message_flag(const Packet& msg) {
    return (msg.setup >> 4) & 0x03;
}

inline uint8_t get_message_cmd(const Packet& msg) {
    return msg.setup & 0x0F;
}

inline uint16_t get_message_data(const Packet& msg) {
    return msg.data;
}

inline uint8_t get_message_crc(const Packet& msg) {
    return msg.crc;
}

inline Packet build_packet(uint8_t setup, uint16_t data, uint8_t crc) {
    Packet out;
    out.setup = setup;
    out.data = data;
    out.crc = crc;
    return out;
}

inline uint8_t make_setup(uint8_t msg_type, uint8_t flag, uint8_t cmd) {
    return static_cast<uint8_t>(((msg_type & 0x03) << 6) |
                                ((flag & 0x03) << 4) |
                                (cmd & 0x0F));
}

// Functions for raspi

// not as function, put right after SPI read
// void respond_packet(Packet msg) {
//     uint8_t msg_type = get_msg_type();
//     // Check for pi requests
//     if (msg_type == MsgType.REQ) 
//     {
//         // Send format
//         // Type flag cmd   data (size) crc
//         // 11   01   0000
//         Packet new_request;
//         new_request.setup = 0b11010000;
//         new_request.data = 0; // TODO Set this to number of bytes of incoming message
//         new_request.crc = 0; // TODO crc
//     }
//     else if (msg_type == MsgType.ERR)
//     {
        
//     }
//     else if (msg_type == MsgType.DATA)
//     {
        
//     }
//     else if (msg_type == MsgType.ACK)
//     {

//     }
// }

// Function for radio