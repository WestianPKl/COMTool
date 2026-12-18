#pragma once

#include <span>
#include <vector>
#include <cstdint>

bool ping(std::span<uint8_t> buffer, uint8_t sequence);
bool get_controller_info(std::span<uint8_t> buffer, uint8_t sequence);
bool get_cards_info(std::span<uint8_t> buffer, uint8_t sequence);
bool get_communication_status(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot);
bool identify_card(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot);
bool get_relay(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t relay);
bool set_relay(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t relay, uint8_t state);
bool get_digital_output(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t output);
bool set_digital_output(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t output, uint8_t state);
bool get_pwm(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t pwm);
bool set_pwm(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t pwm, uint8_t duty_cycle);
bool get_power_card_info(std::span<uint8_t> buffer, uint8_t sequence);
bool get_adc_data(std::span<uint8_t> buffer, uint8_t sequence);
bool get_ina_data(std::span<uint8_t> buffer, uint8_t sequence);
bool i2c_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t clock_frequency, uint8_t addressing_mode);
bool i2c_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint16_t address, std::span<const uint8_t> data);
bool i2c_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint16_t address, uint16_t length);
bool i2c_reg_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint16_t address, uint8_t reg, std::span<const uint8_t> data);
bool i2c_reg_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint16_t address, uint8_t reg, uint16_t length);
bool spi_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t frequency, uint8_t cpol, uint8_t cpha, uint8_t bit_order, uint8_t data_size);
bool spi_transfer_byte(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint8_t data);
bool spi_transfer_word(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, std::span<const uint8_t> data);
bool uart_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits);
bool uart_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, std::span<const uint8_t> data);
bool uart_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot);
bool rs232_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits);
bool rs232_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, std::span<const uint8_t> data);
bool rs232_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot);
bool rs485_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits);
bool rs485_write(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, std::span<const uint8_t> data);
bool rs485_read(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot);
bool can_config(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t nominal_bitrate, uint32_t data_bitrate, uint8_t fd_enabled, uint8_t brs_enabled, uint8_t mode, uint8_t can_termination);
bool can_std_send(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t id, std::span<const uint8_t> data);
bool can_fd_send(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t id, std::span<const uint8_t> data);
bool can_ext_std_send(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t id, std::span<const uint8_t> data);
bool can_ext_fd_send(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot, uint32_t id, std::span<const uint8_t> data);
bool can_receive(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot);
bool multipart_test(std::span<uint8_t> buffer, uint8_t sequence, uint8_t slot);
