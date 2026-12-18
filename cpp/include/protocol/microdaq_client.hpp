#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>
#include "protocol/microdaq_types.hpp"
#include "protocol/response_parser.hpp"
#include "protocol/microdaq_protocol.hpp"
#include "core/i_communicator.hpp"


class MicroDAQClient
{
    private:
        ICommunicator& connection_;
        uint8_t sequence_{0};

        std::vector<uint8_t> buffer_;
        uint8_t next_sequence()
        {
            return sequence_++;
        };

        static constexpr size_t kHeaderSize = 3;
        static constexpr size_t kFrameOverhead = 8;
        static constexpr size_t kMaxPayload = 4096;

        void receive_exact(std::span<uint8_t> out)
        {
            while (!out.empty()) {
                size_t bytes_read = 0;
                if (!connection_.receive(out, bytes_read) || bytes_read == 0) {
                    throw std::runtime_error("Failed to receive exact number of bytes");
                }
                out = out.subspan(bytes_read);
            }
        };
        
        ResponseFrame exchange(std::span<const uint8_t> request, uint8_t expected_sequence)
        {
            if (!connection_.send(request)) {
                throw std::runtime_error("Failed to send data");
            }

            buffer_.assign(kHeaderSize, 0);
            receive_exact(buffer_);

            if (buffer_[0] != MAGIC) {
                throw std::runtime_error("Invalid response header");
            }

            const size_t length = static_cast<size_t>(buffer_[1] << 8 | buffer_[2]);
            if (length > kMaxPayload) {
                throw std::runtime_error("Response too large");
            }

            buffer_.resize(kFrameOverhead + length);
            receive_exact(std::span<uint8_t>(buffer_).subspan(kHeaderSize));

            const auto response = parse_response(buffer_);
            if (response.sequence != expected_sequence) {
                throw std::runtime_error("Sequence mismatch");
            }

            if (response.command != request[4]) {
                throw std::runtime_error("Command mismatch");
            }

            return response;
        };

    public:
        explicit MicroDAQClient(ICommunicator& connection) : connection_(connection) {}

        bool connect();
        bool disconnect();

        bool ping();
        ControllerInfo get_controller_info();
        CardsInfo get_cards_info();
        CardInfo get_power_card_info();
        CommunicationState get_communication_state(uint8_t slot);
        bool identify(uint8_t slot);
        GetOutputResponse get_relay_state(uint8_t slot,uint8_t relay);
        SetOutputResponse set_relay_state(uint8_t slot, uint8_t relay, uint8_t state);
        GetOutputResponse get_digital_output_state(uint8_t slot,uint8_t output);
        SetOutputResponse set_digital_output_state(uint8_t slot, uint8_t output, uint8_t state);
        GetPwmResponse get_pwm_state(uint8_t slot, uint8_t pwm);
        SetPwmResponse set_pwm_state(uint8_t slot, uint8_t pwm, uint8_t duty_cycle);
        INAData get_ina_data();
        ADCData get_adc_data();
        bool set_i2c_config(uint8_t slot, uint32_t clock_frequency, uint8_t addressing_mode);
        bool set_i2c_write(uint8_t slot, uint16_t address, std::span<const uint8_t> data);
        CommunicationBytes get_i2c_read(uint8_t slot, uint16_t address, uint16_t length);
        bool set_i2c_reg_write(uint8_t slot, uint16_t address, uint8_t reg, std::span<const uint8_t> data);
        CommunicationBytes get_i2c_reg_read(uint8_t slot, uint16_t address, uint8_t reg, uint16_t length);
        bool set_spi_config(uint8_t slot, uint32_t frequency, uint8_t cpol, uint8_t cpha, uint8_t bit_order, uint8_t data_size);
        CommunicationBit set_spi_transfer_byte(uint8_t slot, uint8_t data);
        CommunicationBytes set_spi_transfer_word(uint8_t slot, std::span<const uint8_t> data);
        bool set_uart_config(uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits);
        bool set_uart_write(uint8_t slot, std::span<const uint8_t> data);
        CommunicationBytes get_uart_read(uint8_t slot);
        bool set_rs232_config(uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits);
        bool set_rs232_write(uint8_t slot, std::span<const uint8_t> data);
        CommunicationBytes get_rs232_read(uint8_t slot);
        bool set_rs485_config(uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits);
        bool set_rs485_write(uint8_t slot, std::span<const uint8_t> data);
        CommunicationBytes get_rs485_read(uint8_t slot);
        bool set_can_config(uint8_t slot, uint32_t nominal_bitrate, uint32_t data_bitrate, uint8_t fd_enabled, uint8_t brs_enabled, uint8_t mode, uint8_t can_termination);
        bool set_can_std_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data);
        bool set_can_fd_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data);
        bool set_can_ext_std_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data);
        bool set_can_ext_fd_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data);
        CommunicationCAN get_can_receive(uint8_t slot);
        bool set_multipart_test(uint8_t slot);
};