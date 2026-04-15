#include <cstdint>

struct Packet {
    uint8_t setup;
    uint16_t data;
    uint8_t crc;
};

enum MsgType {
    REQ,
    ERR,
    DATA,
    ACK
};

uint8_t get_msg_type(Packet msg) {
    return msg >> 30;
}
uint8_t get_message_flag(Packet msg) {
    msg >>= 28;
    msg &= 0b0011;
    return msg;
}

uint16_t get_message_data(Packet msg) {
    msg = msg >> 8;
    uint16_t out = msg | 0x0FFFF;
}

uint8_t get_message_crc(Packet msg) {
    uint8_t out = static_cast<uint8_t>(msg);
}

Packet build_packet(uint8_t setup, uint16_t data, uint8_t crc) {
    Packet out;
    out.setup = setup;
    out.data = data;
    out.crc = crc;
    return out;
}

// Functions for raspi

// not as function, put right after SPI read
void respond_packet(Packet msg) {
    uint8_t msg_type = get_msg_type();
    // Check for pi requests
    if (msg_type == MsgType.REQ) 
    {
        // Send format
        // Type flag cmd   data (size) crc
        // 11   01   0000
        Packet new_request;
        new_request.setup = 0b11010000;
        new_request.data = 0; // TODO Set this to number of bytes of incoming message
        new_request.crc = 0; // TODO crc
    }
    else if (msg_type == MsgType.ERR)
    {
        
    }
    else if (msg_type == MsgType.DATA)
    {
        
    }
    else if (msg_type == MsgType.ACK)
    {

    }
}

// Function for radio