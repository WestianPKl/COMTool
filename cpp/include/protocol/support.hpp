#pragma once

#include <span>
#include <vector>
#include <cstdint>
#include "protocol/microdaq_types.hpp"

#define MAGIC 0xAA
#define CARD_INFO_SIZE = 47

enum Command : uint8_t {
    CMD_PING = 0x00,
    CMD_GET_CONTROLLER_INFO = 0x01,
    CMD_GET_CARDS_INFO = 0x10,
    CMD_IDENTIFY_CARD = 0x11,
    CMD_GET_RELAY = 0x20,
    CMD_SET_RELAY = 0x21,
    CMD_GET_DIGITAL_OUTPUT = 0x22,
    CMD_SET_DIGITAL_OUTPUT = 0x23,
    CMD_GET_PWM = 0x24,
    CMD_SET_PWM = 0x25,
    CMD_GET_POWER_CARD_INFO = 0x30,
    CMD_GET_ADC_DATA = 0x31,
    CMD_GET_INA_DATA = 0x32,
    CMD_I2C_CONFIG = 0x40,
    CMD_I2C_WRITE = 0x41,
    CMD_I2C_READ = 0x42,
    CMD_I2C_REG_WRITE = 0x43,
    CMD_I2C_REG_READ = 0x44,
    CMD_SPI_CONFIG = 0x45,
    CMD_SPI_TRANSFER_BYTE = 0x46,
    CMD_SPI_TRANSFER_WORD = 0x47,
    CMD_UART_CONFIG = 0x48,
    CMD_UART_WRITE = 0x49,
    CMD_UART_READ = 0x4A,
    CMD_RS232_CONFIG = 0x4B,
    CMD_RS232_WRITE = 0x4C,
    CMD_RS232_READ = 0x4D,
    CMD_RS485_CONFIG = 0x4E,
    CMD_RS485_WRITE = 0x4F,
    CMD_RS485_READ = 0x50,
    CMD_CAN_CONFIG = 0x51,
    CMD_CAN_STD_SEND = 0x52,
    CMD_CAN_FD_SEND = 0x53,
    CMD_CAN_RECEIVE = 0x54,
    CMD_CAN_EXT_STD_SEND = 0x55,
    CMD_CAN_EXT_FD_SEND = 0x56,
    CMD_GET_COMM_STATUS = 0x57,
    CMD_MULTIPART_TEST = 0xFF
};

enum CommunicationStatus : uint8_t {
    COMM_STATUS_OK = 0x40,
    COMM_STATUS_ERROR = 0x7F,
    COMM_STATUS_BUSY = 0x41,
    COMM_STATUS_TIMEOUT = 0x42
};

uint8_t crc8_atm(std::span<const uint8_t> data);
uint16_t crc16_ccitt(std::span<const uint8_t> data);
uint32_t crc32(std::span<const uint8_t> data);
bool big_endian_coder_16bit(std::span<uint8_t> &data, uint16_t value);
bool little_endian_coder_16bit(std::span<uint8_t> &data, uint16_t value);
uint16_t big_endian_decoder_16bit(std::span<const uint8_t> data);
uint16_t little_endian_decoder_16bit(std::span<const uint8_t> data);
bool big_endian_coder_32bit(std::span<uint8_t> &data, uint32_t value);
bool little_endian_coder_32bit(std::span<uint8_t> &data, uint32_t value);
uint32_t big_endian_decoder_32bit(std::span<const uint8_t> data);
uint32_t little_endian_decoder_32bit(std::span<const uint8_t> data);
bool build_request(std::span<uint8_t> buffer, const RequestFrame &request);

