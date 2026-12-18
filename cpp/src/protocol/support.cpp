#include "protocol/support.hpp"

uint8_t crc8_atm(std::span<const uint8_t> data)
{
    uint8_t crc = 0x00;

    if (data.empty()) return 0;

    for (uint32_t i = 0; i < data.size(); i++) {
        crc ^= data[i];
        for (uint8_t b = 0; b < 8; b++) {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x07;
            else
                crc <<= 1;
        }
    }
    return crc;
}

uint16_t crc16_ccitt(std::span<const uint8_t> data)
{   
    uint16_t crc = 0xFFFF;

    if (data.empty()) return 0;

    for (uint32_t i = 0; i < data.size(); i++) {
        crc ^= (uint16_t)data[i] << 8;
        for (uint8_t b = 0; b < 8; b++) {
            if (crc & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
        }
    }
    return crc;
}

uint32_t crc32(std::span<const uint8_t> data)
{
    if (data.empty())
    {
        return 0U;
    }

    uint32_t crc = 0xFFFFFFFFU;
    for (uint32_t i = 0U; i < data.size(); i++)
    {
        crc ^= data[i];
        for (uint8_t b = 0U; b < 8U; b++){
            if ((crc & 1U) != 0U){
                crc = (crc >> 1U) ^ 0xEDB88320U;
            }
            else{
                crc >>= 1U;
            }
        }
    }
    return crc ^ 0xFFFFFFFFU;
}

bool big_endian_coder_16bit(std::span<uint8_t> &data, uint16_t value)
{
    if (data.size() < 2) {
        return false;
    }
    data[0] = static_cast<uint8_t>(value >> 8);
    data[1] = static_cast<uint8_t>(value & 0xFF);
    return true;
};

bool little_endian_coder_16bit(std::span<uint8_t> &data, uint16_t value)
{
    if (data.size() < 2) {
        return false;
    }
    data[0] = static_cast<uint8_t>(value & 0xFF);
    data[1] = static_cast<uint8_t>(value >> 8);
    return true;
};

uint16_t big_endian_decoder_16bit(std::span<const uint8_t> data)
{
    if (data.size() < 2) {
        return 0;
    }
    return (static_cast<uint16_t>(data[0]) << 8) | static_cast<uint16_t>(data[1]);
};
uint16_t little_endian_decoder_16bit(std::span<const uint8_t> data)
{
    if (data.size() < 2) {
        return 0;
    }
    return (static_cast<uint16_t>(data[1]) << 8) | static_cast<uint16_t>(data[0]);
}

bool big_endian_coder_32bit(std::span<uint8_t> &data, uint32_t value)
{
    if (data.size() < 4) {
        return false;
    }
    data[0] = static_cast<uint8_t>(value >> 24);
    data[1] = static_cast<uint8_t>((value >> 16) & 0xFF);
    data[2] = static_cast<uint8_t>((value >> 8) & 0xFF);
    data[3] = static_cast<uint8_t>(value & 0xFF);
    return true;
};

bool little_endian_coder_32bit(std::span<uint8_t> &data, uint32_t value)
{
    if (data.size() < 4) {
        return false;
    }
    data[0] = static_cast<uint8_t>(value & 0xFF);
    data[1] = static_cast<uint8_t>((value >> 8) & 0xFF);
    data[2] = static_cast<uint8_t>((value >> 16) & 0xFF);
    data[3] = static_cast<uint8_t>(value >> 24);
    return true;
};

uint32_t big_endian_decoder_32bit(std::span<const uint8_t> data)
{
    if (data.size() < 4) {
        return 0;
    }
    return (static_cast<uint32_t>(data[0]) << 24) |
           (static_cast<uint32_t>(data[1]) << 16) |
           (static_cast<uint32_t>(data[2]) << 8) |
           static_cast<uint32_t>(data[3]);
};
uint32_t little_endian_decoder_32bit(std::span<const uint8_t> data)
{
    if (data.size() < 4) {
        return 0;
    }
    return (static_cast<uint32_t>(data[3]) << 24) |
           (static_cast<uint32_t>(data[2]) << 16) |
           (static_cast<uint32_t>(data[1]) << 8) |
           static_cast<uint32_t>(data[0]);
}

bool build_request(std::span<uint8_t> buffer, const RequestFrame &request)
{
    uint16_t length = request.payload.size();

    buffer[0] = MAGIC;
    auto length_field = buffer.subspan(1, 2);
    big_endian_coder_16bit(length_field, length);
    buffer[3] = request.sequence;
    buffer[4] = request.command;

    for (uint16_t i = 0; i < request.payload.size(); i++) {
        buffer[5 + i] = request.payload[i];
    }
    uint16_t crc = crc16_ccitt(buffer.subspan(1, 4 + request.payload.size()));
    
    auto crc_field = buffer.subspan(5 + request.payload.size(), 2);
    big_endian_coder_16bit(crc_field, crc);

    return true;
}