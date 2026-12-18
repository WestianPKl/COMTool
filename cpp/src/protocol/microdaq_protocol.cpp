#include <stdexcept>
#include <string>
#include "protocol/support.hpp"
#include "protocol/microdaq_types.hpp"
#include "protocol/microdaq_protocol.hpp"


bool ping(std::span<uint8_t> buffer, uint8_t sequence)
{
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_PING,
        .payload = {}
    };
    return build_request(buffer, data);
}

bool get_controller_info(std::span<uint8_t> buffer, uint8_t sequence)
{
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_GET_CONTROLLER_INFO,
        .payload = {}
    };
    return build_request(buffer, data);
}

bool get_cards_info(std::span<uint8_t> buffer, uint8_t sequence)
{
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_GET_CARDS_INFO,
        .payload = {}
    };
    return build_request(buffer, data);
}

bool get_communication_status(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot)
{
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_GET_COMM_STATUS,
        .payload = {&slot, 1}
    };
    return build_request(buffer, data);
}

bool identify_card(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot)
{
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_IDENTIFY_CARD,
        .payload = {&slot, 1}
    };
    return build_request(buffer, data);
}

bool get_relay(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t relay)
{
    std::array<uint8_t, 2> payload;
    payload[0] = slot;
    payload[1] = relay;
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_GET_RELAY,
        .payload = {payload.data(), 2}
    };
    return build_request(buffer, data);
}

bool set_relay(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t relay, uint8_t state)
{
    std::array<uint8_t, 3> payload;
    payload[0] = slot;
    payload[1] = relay;
    payload[2] = state;
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_SET_RELAY,
        .payload = {payload.data(), 3}
    };
    return build_request(buffer, data);
}

bool get_digital_output(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t output)
{
    std::array<uint8_t, 2> payload;
    payload[0] = slot;
    payload[1] = output;
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_GET_DIGITAL_OUTPUT,
        .payload = {payload.data(), 2}
    };
    return build_request(buffer, data);
}

bool set_digital_output(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t output, uint8_t state)
{
    std::array<uint8_t, 3> payload;
    payload[0] = slot;
    payload[1] = output;
    payload[2] = state;
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_SET_DIGITAL_OUTPUT,
        .payload = {payload.data(), 3}
    };
    return build_request(buffer, data);
}

bool get_pwm(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t pwm)
{
    std::array<uint8_t, 2> payload;
    payload[0] = slot;
    payload[1] = pwm;
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_GET_PWM,
        .payload = {payload.data(), 2}
    };
    return build_request(buffer, data);
}

bool set_pwm(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t pwm, uint8_t duty_cycle)
{
    std::array<uint8_t, 3> payload;
    payload[0] = slot;
    payload[1] = pwm;
    payload[2] = duty_cycle;
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_SET_PWM,
        .payload = {payload.data(), 3}
    };
    return build_request(buffer, data);
}

bool get_power_card_info(std::span<uint8_t> buffer, uint8_t sequence)
{
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_GET_POWER_CARD_INFO,
        .payload = {}
    };
    return build_request(buffer, data);
}

bool get_adc_data(std::span<uint8_t> buffer, uint8_t sequence)
{
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_GET_ADC_DATA,
        .payload = {}
    };
    return build_request(buffer, data);
}

bool get_ina_data(std::span<uint8_t> buffer, uint8_t sequence)
{
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_GET_INA_DATA,
        .payload = {}
    };
    return build_request(buffer, data);
}

bool i2c_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t clock_frequency, uint8_t addressing_mode)
{
    std::array<uint8_t, 6> payload;
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((clock_frequency >> 24) & 0xFF);
    payload[2] = static_cast<uint8_t>((clock_frequency >> 16) & 0xFF);
    payload[3] = static_cast<uint8_t>((clock_frequency >> 8) & 0xFF);
    payload[4] = static_cast<uint8_t>(clock_frequency & 0xFF);
    payload[5] = addressing_mode;
    const RequestFrame data = {
        .sequence = sequence,
        .command = CMD_I2C_CONFIG,
        .payload = {payload.data(), 6}
    };
    return build_request(buffer, data);
}

bool i2c_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint16_t address, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(5 + data.size());
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((address >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(address & 0xFF);
    uint16_t length = static_cast<uint16_t>(data.size());
    payload[3] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[4] = static_cast<uint8_t>(length & 0xFF);
    std::copy(data.begin(), data.end(), payload.begin() + 5);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_I2C_WRITE,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool i2c_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint16_t address, uint16_t length)
{
    std::vector<uint8_t> payload(5);
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((address >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(address & 0xFF);
    payload[3] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[4] = static_cast<uint8_t>(length & 0xFF);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_I2C_READ,
        .payload = {payload.data(), 5}
    };
    return build_request(buffer, request);
}

bool i2c_reg_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint16_t address, uint8_t reg, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(6 + data.size());
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((address >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(address & 0xFF);
    payload[3] = reg;
    uint16_t length = static_cast<uint16_t>(data.size());
    payload[4] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[5] = static_cast<uint8_t>(length & 0xFF);
    std::copy(data.begin(), data.end(), payload.begin() + 6);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_I2C_REG_WRITE,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool i2c_reg_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint16_t address, uint8_t reg, uint16_t length)
{
    std::vector<uint8_t> payload(6);
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((address >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(address & 0xFF);
    payload[3] = reg;
    payload[4] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[5] = static_cast<uint8_t>(length & 0xFF);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_I2C_REG_READ,
        .payload = {payload.data(), 6}
    };
    return build_request(buffer, request);
}

bool spi_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t frequency, uint8_t cpol, uint8_t cpha, uint8_t bit_order, uint8_t data_size)
{
    std::array<uint8_t, 9> payload;
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((frequency >> 24) & 0xFF);
    payload[2] = static_cast<uint8_t>((frequency >> 16) & 0xFF);
    payload[3] = static_cast<uint8_t>((frequency >> 8) & 0xFF);
    payload[4] = static_cast<uint8_t>(frequency & 0xFF);
    payload[5] = cpol;
    payload[6] = cpha;
    payload[7] = bit_order;
    payload[8] = data_size;
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_SPI_CONFIG,
        .payload = {payload.data(), 9}
    };
    return build_request(buffer, request);
}

bool spi_transfer_byte(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t data)
{
    std::vector<uint8_t> payload(2);
    payload[0] = slot;
    payload[1] = data;
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_SPI_TRANSFER_BYTE,
        .payload = {payload.data(), static_cast<uint16_t>(2)}
    };
    return build_request(buffer, request);
}

bool spi_transfer_word(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(3 + data.size());
    payload[0] = slot;
    uint16_t length = static_cast<uint16_t>(data.size());
    payload[1] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(length & 0xFF);
    std::copy(data.begin(), data.end(), payload.data() + 3);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_SPI_TRANSFER_WORD,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool uart_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits)
{
    std::array<uint8_t, 8> payload;
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((baud_rate >> 24) & 0xFF);
    payload[2] = static_cast<uint8_t>((baud_rate >> 16) & 0xFF);
    payload[3] = static_cast<uint8_t>((baud_rate >> 8) & 0xFF);
    payload[4] = static_cast<uint8_t>(baud_rate & 0xFF);
    payload[5] = data_bits;
    payload[6] = parity;
    payload[7] = stop_bits;
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_UART_CONFIG,
        .payload = {payload.data(), 8}
    };
    return build_request(buffer, request);
}

bool uart_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(3 + data.size());
    payload[0] = slot;
    uint16_t length = static_cast<uint16_t>(data.size());
    payload[1] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(length & 0xFF);
    std::copy(data.begin(), data.end(), payload.data() + 3);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_UART_WRITE,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool uart_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot)
{
    std::vector<uint8_t> payload = {slot};
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_UART_READ,
        .payload = {payload.data(), 1}
    };
    return build_request(buffer, request);
}

bool rs232_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits)
{
    std::array<uint8_t, 8> payload;
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((baud_rate >> 24) & 0xFF);
    payload[2] = static_cast<uint8_t>((baud_rate >> 16) & 0xFF);
    payload[3] = static_cast<uint8_t>((baud_rate >> 8) & 0xFF);
    payload[4] = static_cast<uint8_t>(baud_rate & 0xFF);
    payload[5] = data_bits;
    payload[6] = parity;
    payload[7] = stop_bits;
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_RS232_CONFIG,
        .payload = {payload.data(), 8}
    };
    return build_request(buffer, request);
}

bool rs232_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(3 + data.size());
    payload[0] = slot;
    uint16_t length = static_cast<uint16_t>(data.size());
    payload[1] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(length & 0xFF);
    std::copy(data.begin(), data.end(), payload.data() + 3);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_RS232_WRITE,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool rs232_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot)
{
    std::vector<uint8_t> payload = {slot};
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_RS232_READ,
        .payload = {payload.data(), 1}
    };
    return build_request(buffer, request);
}

bool rs485_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits)
{
    std::array<uint8_t, 8> payload;
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((baud_rate >> 24) & 0xFF);
    payload[2] = static_cast<uint8_t>((baud_rate >> 16) & 0xFF);
    payload[3] = static_cast<uint8_t>((baud_rate >> 8) & 0xFF);
    payload[4] = static_cast<uint8_t>(baud_rate & 0xFF);
    payload[5] = data_bits;
    payload[6] = parity;
    payload[7] = stop_bits;
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_RS485_CONFIG,
        .payload = {payload.data(), 8}
    };
    return build_request(buffer, request);
}

bool rs485_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(3 + data.size());
    payload[0] = slot;
    uint16_t length = static_cast<uint16_t>(data.size());
    payload[1] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(length & 0xFF);
    std::copy(data.begin(), data.end(), payload.data() + 3);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_RS485_WRITE,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool rs485_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot)
{
    std::vector<uint8_t> payload = {slot};
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_RS485_READ,
        .payload = {payload.data(), 1}
    };
    return build_request(buffer, request);
}

bool can_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t nominal_bitrate, uint32_t data_bitrate, uint8_t fd_enabled, uint8_t brs_enabled, uint8_t mode, uint8_t can_termination)
{
    std::array<uint8_t, 13> payload;
    payload[0] = slot;
    payload[1] = static_cast<uint8_t>((nominal_bitrate >> 24) & 0xFF);
    payload[2] = static_cast<uint8_t>((nominal_bitrate >> 16) & 0xFF);
    payload[3] = static_cast<uint8_t>((nominal_bitrate >> 8) & 0xFF);
    payload[4] = static_cast<uint8_t>(nominal_bitrate & 0xFF);
    payload[5] = static_cast<uint8_t>((data_bitrate >> 24) & 0xFF);
    payload[6] = static_cast<uint8_t>((data_bitrate >> 16) & 0xFF);
    payload[7] = static_cast<uint8_t>((data_bitrate >> 8) & 0xFF);
    payload[8] = static_cast<uint8_t>(data_bitrate & 0xFF);
    payload[9] = fd_enabled;
    payload[10] = brs_enabled;
    payload[11] = mode;
    payload[12] = can_termination;
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_CAN_CONFIG,
        .payload = {payload.data(), 13}
    };
    return build_request(buffer, request);
}

bool can_std_send(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t id, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(7 + data.size());
    payload[0] = slot;
    uint16_t length = static_cast<uint16_t>(4 + data.size());
    payload[1] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(length & 0xFF);
    payload[3] = static_cast<uint8_t>((id >> 24) & 0xFF);
    payload[4] = static_cast<uint8_t>((id >> 16) & 0xFF);
    payload[5] = static_cast<uint8_t>((id >> 8) & 0xFF);
    payload[6] = static_cast<uint8_t>(id & 0xFF);
    std::copy(data.begin(), data.end(), payload.data() + 7);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_CAN_STD_SEND,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool can_fd_send(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t id, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(7 + data.size());
    payload[0] = slot;
    uint16_t length = static_cast<uint16_t>(4 + data.size());
    payload[1] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(length & 0xFF);
    payload[3] = static_cast<uint8_t>((id >> 24) & 0xFF);
    payload[4] = static_cast<uint8_t>((id >> 16) & 0xFF);
    payload[5] = static_cast<uint8_t>((id >> 8) & 0xFF);
    payload[6] = static_cast<uint8_t>(id & 0xFF);
    std::copy(data.begin(), data.end(), payload.data() + 7);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_CAN_FD_SEND,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool can_ext_std_send(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t id, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(7 + data.size());
    payload[0] = slot;
    uint16_t length = static_cast<uint16_t>(4 + data.size());
    payload[1] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(length & 0xFF);
    payload[3] = static_cast<uint8_t>((id >> 24) & 0xFF);
    payload[4] = static_cast<uint8_t>((id >> 16) & 0xFF);
    payload[5] = static_cast<uint8_t>((id >> 8) & 0xFF);
    payload[6] = static_cast<uint8_t>(id & 0xFF);
    std::copy(data.begin(), data.end(), payload.data() + 7);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_CAN_EXT_STD_SEND,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool can_ext_fd_send(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t id, std::span<const uint8_t> data)
{
    std::vector<uint8_t> payload(7 + data.size());
    payload[0] = slot;
    uint16_t length = static_cast<uint16_t>(4 + data.size());
    payload[1] = static_cast<uint8_t>((length >> 8) & 0xFF);
    payload[2] = static_cast<uint8_t>(length & 0xFF);
    payload[3] = static_cast<uint8_t>((id >> 24) & 0xFF);
    payload[4] = static_cast<uint8_t>((id >> 16) & 0xFF);
    payload[5] = static_cast<uint8_t>((id >> 8) & 0xFF);
    payload[6] = static_cast<uint8_t>(id & 0xFF);
    std::copy(data.begin(), data.end(), payload.data() + 7);
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_CAN_EXT_FD_SEND,
        .payload = payload
    };
    return build_request(buffer, request);
}

bool can_receive(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot)
{
    std::vector<uint8_t> payload(1);
    payload[0] = slot;
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_CAN_RECEIVE,
        .payload = {payload.data(), 1}
    };
    return build_request(buffer, request);
}

bool multipart_test(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot)
{
    std::array<uint8_t, 1> payload;
    payload[0] = slot;
    const RequestFrame request = {
        .sequence = sequence,
        .command = CMD_MULTIPART_TEST,
        .payload = {payload.data(), 1}
    };
    return build_request(buffer, request);
}