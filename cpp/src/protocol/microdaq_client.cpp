#include "protocol/microdaq_client.hpp"


bool MicroDAQClient::connect()
{
    if (connection_.is_connected())
        return true;
    return connection_.connect();
}

bool MicroDAQClient::disconnect()
{
    if (!connection_.is_connected())
        return true;
    return connection_.disconnect();
}
bool MicroDAQClient::ping()
{
    if (!connection_.is_connected())
        return false;

    std::array<uint8_t, 7> buffer{};

    const auto sequence = next_sequence();

    if (!::ping(buffer, sequence))
        return false;

    const auto response = exchange(buffer, sequence);

    return ping_response(response);
}

ControllerInfo MicroDAQClient::get_controller_info()
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");
    
    std::array<uint8_t, 7> buffer{};

    const auto sequence = next_sequence();

    if (!::get_controller_info(buffer, sequence))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return controller_info_response(response);
}

CardsInfo MicroDAQClient::get_cards_info()
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 7> buffer{};

    const auto sequence = next_sequence();

    if (!::get_cards_info(buffer, sequence))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return cards_info_response(response);
}

CardInfo MicroDAQClient::get_power_card_info()
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 7> buffer{};

    const auto sequence = next_sequence();

    if (!::get_power_card_info(buffer, sequence))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return power_card_info_response(response);
}


CommunicationState MicroDAQClient::get_communication_state(uint8_t slot)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 8> buffer{};

    const auto sequence = next_sequence();

    if (!::get_communication_status(buffer, sequence, slot))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_status_response(response);
}


bool MicroDAQClient::identify(uint8_t slot)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 8> buffer{};

    const auto sequence = next_sequence();

    if (!::identify_card(buffer, sequence, slot))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return identify_card_response(response);
}

GetOutputResponse MicroDAQClient::get_relay_state(uint8_t slot, uint8_t relay)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 9> buffer{};

    const auto sequence = next_sequence();

    if (!::get_relay(buffer, sequence, slot, relay))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return get_output_response(response);
}

SetOutputResponse MicroDAQClient::set_relay_state(uint8_t slot, uint8_t relay, uint8_t state)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 10> buffer{};

    const auto sequence = next_sequence();

    if (!::set_relay(buffer, sequence, slot, relay, state))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return set_output_response(response);
}

GetOutputResponse MicroDAQClient::get_digital_output_state(uint8_t slot, uint8_t output)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 9> buffer{};

    const auto sequence = next_sequence();

    if (!::get_digital_output(buffer, sequence, slot, output))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return get_output_response(response);
}

SetOutputResponse MicroDAQClient::set_digital_output_state(uint8_t slot, uint8_t output, uint8_t state)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 10> buffer{};

    const auto sequence = next_sequence();

    if (!::set_digital_output(buffer, sequence, slot, output, state))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return set_output_response(response);
}

GetPwmResponse MicroDAQClient::get_pwm_state(uint8_t slot, uint8_t pwm)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 9> buffer{};

    const auto sequence = next_sequence();

    if (!::get_pwm(buffer, sequence, slot, pwm))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return get_pwm_response(response);
}

SetPwmResponse MicroDAQClient::set_pwm_state(uint8_t slot, uint8_t pwm, uint8_t duty_cycle)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 10> buffer{};

    const auto sequence = next_sequence();

    if (!::set_pwm(buffer, sequence, slot, pwm, duty_cycle))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return set_pwm_response(response);
}

INAData MicroDAQClient::get_ina_data()
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 7> buffer{};

    const auto sequence = next_sequence();

    if (!::get_ina_data(buffer, sequence))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return ina_data_response(response);
}

ADCData MicroDAQClient::get_adc_data()
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 7> buffer{};

    const auto sequence = next_sequence();

    if (!::get_adc_data(buffer, sequence))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return adc_data_response(response);
}

bool MicroDAQClient::set_i2c_config(uint8_t slot, uint32_t clock_frequency, uint8_t addressing_mode)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 13> buffer{};

    const auto sequence = next_sequence();

    if (!i2c_config(buffer, sequence, slot, clock_frequency, addressing_mode))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

bool MicroDAQClient::set_i2c_write(uint8_t slot, uint16_t address, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(12 + data.size());

    const auto sequence = next_sequence();

    if (!i2c_write(buffer, sequence, slot, address, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

CommunicationBytes MicroDAQClient::get_i2c_read(uint8_t slot, uint16_t address, uint16_t length)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 12> buffer{};

    const auto sequence = next_sequence();

    if (!i2c_read(buffer, sequence, slot, address, length))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_bytes_response(response);
}

bool MicroDAQClient::set_i2c_reg_write(uint8_t slot, uint16_t address, uint8_t reg, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(13 + data.size());

    const auto sequence = next_sequence();

    if (!i2c_reg_write(buffer, sequence, slot, address, reg, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

CommunicationBytes MicroDAQClient::get_i2c_reg_read(uint8_t slot, uint16_t address, uint8_t reg, uint16_t length)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 13> buffer{};

    const auto sequence = next_sequence();

    if (!i2c_reg_read(buffer, sequence, slot, address, reg, length))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_bytes_response(response);
}

bool MicroDAQClient::set_spi_config(uint8_t slot, uint32_t frequency, uint8_t cpol, uint8_t cpha, uint8_t bit_order, uint8_t data_size)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 16> buffer{};

    const auto sequence = next_sequence();

    if (!spi_config(buffer, sequence, slot, frequency, cpol, cpha, bit_order, data_size))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

CommunicationBit MicroDAQClient::set_spi_transfer_byte(uint8_t slot, uint8_t data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 9> buffer{};

    const auto sequence = next_sequence();

    if (!spi_transfer_byte(buffer, sequence, slot, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_bit_response(response);
}

CommunicationBytes MicroDAQClient::set_spi_transfer_word(uint8_t slot, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(10 + data.size());

    const auto sequence = next_sequence();

    if (!spi_transfer_word(buffer, sequence, slot, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_bytes_response(response);
}

bool MicroDAQClient::set_uart_config(uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 15> buffer{};

    const auto sequence = next_sequence();

    if (!uart_config(buffer, sequence, slot, baud_rate, data_bits, parity, stop_bits))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

bool MicroDAQClient::set_uart_write(uint8_t slot, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(10 + data.size());

    const auto sequence = next_sequence();

    if (!uart_write(buffer, sequence, slot, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

CommunicationBytes MicroDAQClient::get_uart_read(uint8_t slot)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 8> buffer{};

    const auto sequence = next_sequence();

    if (!uart_read(buffer, sequence, slot))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_bytes_response(response);
}

bool MicroDAQClient::set_rs232_config(uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 15> buffer{};

    const auto sequence = next_sequence();

    if (!rs232_config(buffer, sequence, slot, baud_rate, data_bits, parity, stop_bits))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

bool MicroDAQClient::set_rs232_write(uint8_t slot, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(10 + data.size());

    const auto sequence = next_sequence();

    if (!rs232_write(buffer, sequence, slot, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

CommunicationBytes MicroDAQClient::get_rs232_read(uint8_t slot)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 8> buffer{};

    const auto sequence = next_sequence();

    if (!rs232_read(buffer, sequence, slot))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_bytes_response(response);
}

bool MicroDAQClient::set_rs485_config(uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 15> buffer{};

    const auto sequence = next_sequence();

    if (!rs485_config(buffer, sequence, slot, baud_rate, data_bits, parity, stop_bits))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

bool MicroDAQClient::set_rs485_write(uint8_t slot, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(10 + data.size());

    const auto sequence = next_sequence();

    if (!rs485_write(buffer, sequence, slot, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

CommunicationBytes MicroDAQClient::get_rs485_read(uint8_t slot)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 8> buffer{};

    const auto sequence = next_sequence();

    if (!rs485_read(buffer, sequence, slot))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_bytes_response(response);
}

bool MicroDAQClient::set_can_config(uint8_t slot, uint32_t nominal_bitrate, uint32_t data_bitrate, uint8_t fd_enabled, uint8_t brs_enabled, uint8_t mode, uint8_t can_termination)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 20> buffer{};

    const auto sequence = next_sequence();

    if (!can_config(buffer, sequence, slot, nominal_bitrate, data_bitrate, fd_enabled, brs_enabled, mode, can_termination))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

bool MicroDAQClient::set_can_std_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(14 + data.size());

    const auto sequence = next_sequence();

    if (!can_std_send(buffer, sequence, slot, id, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

bool MicroDAQClient::set_can_fd_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(14 + data.size());

    const auto sequence = next_sequence();

    if (!can_fd_send(buffer, sequence, slot, id, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

bool MicroDAQClient::set_can_ext_std_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(14 + data.size());

    const auto sequence = next_sequence();

    if (!can_ext_std_send(buffer, sequence, slot, id, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

bool MicroDAQClient::set_can_ext_fd_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::vector<uint8_t> buffer(14 + data.size());

    const auto sequence = next_sequence();

    if (!can_ext_fd_send(buffer, sequence, slot, id, data))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

CommunicationCAN MicroDAQClient::get_can_receive(uint8_t slot)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 8> buffer{};

    const auto sequence = next_sequence();

    if (!can_receive(buffer, sequence, slot))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_can_response(response);
}

bool MicroDAQClient::set_multipart_test(uint8_t slot)
{
    if (!connection_.is_connected())
        throw std::runtime_error("Not connected");

    std::array<uint8_t, 8> buffer{};

    const auto sequence = next_sequence();

    if (!multipart_test(buffer, sequence, slot))
        throw std::runtime_error("Failed to build request");

    const auto response = exchange(buffer, sequence);

    return communication_config_response(response);
}

