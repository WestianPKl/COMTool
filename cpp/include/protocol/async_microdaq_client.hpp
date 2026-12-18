#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>
#include <queue>
#include <future>
#include <utility>
#include <thread>
#include <mutex>
#include <functional>
#include <memory>
#include <type_traits>
#include <stop_token>
#include <condition_variable>
#include "protocol/microdaq_client.hpp"


class AsyncMicroDAQClient
{
    private:
        MicroDAQClient client_;

        using Task = std::function<void()>;
        std::queue<Task> tasks_;

        std::mutex mutex_;
        std::condition_variable_any cv_;
        std::jthread worker_;

        template<typename F>
        auto submit_(F&& f) -> std::future<std::invoke_result_t<F>>
        {
            using R = std::invoke_result_t<F>;
            auto task = std::make_shared<std::packaged_task<R()>>(std::forward<F>(f));
            auto future = task->get_future();
            {
                std::lock_guard<std::mutex> lock(mutex_);
                tasks_.push([task] { (*task)(); });
            }
            cv_.notify_one();
            return future;
        }

        bool worker_loop_(std::stop_token stop)
        {
            std::unique_lock<std::mutex> lock(mutex_);
            if (!cv_.wait(lock, stop, [this] { return !tasks_.empty(); }))
            {
                return false;
            }
            auto job = std::move(tasks_.front());
            tasks_.pop();
            lock.unlock();
            job();
            return true;
        }

    public:
        explicit AsyncMicroDAQClient(ICommunicator& connection) : client_{connection} {
            worker_ = std::jthread([this](std::stop_token stop) {
                while (worker_loop_(stop)) {}
            });
        }

        std::future<bool> connect()
        {
            return submit_([this] { return client_.connect(); });
        }

        std::future<bool> disconnect()
        {   
            return submit_([this] {
                return client_.disconnect();
            });
        }

        std::future<bool> ping()
        {
            return submit_([this] { return client_.ping(); });
        }

        std::future<ControllerInfo> get_controller_info()
        {
            return submit_([this] { return client_.get_controller_info(); });
        }

        std::future<CardsInfo> get_cards_info()
        {
            return submit_([this] { return client_.get_cards_info(); });
        }

        std::future<CardInfo> get_power_card_info()
        {
            return submit_([this] { return client_.get_power_card_info(); });
        }

        std::future<CommunicationState> get_communication_state(uint8_t slot)
        {
            return submit_([this, slot] { return client_.get_communication_state(slot); });
        }

        std::future<bool> identify(uint8_t slot)
        {
            return submit_([this, slot] { return client_.identify(slot); });
        }
        
        std::future<GetOutputResponse> get_relay_state(uint8_t slot,uint8_t relay)
        {
            return submit_([this, slot, relay] { return client_.get_relay_state(slot, relay); });
        }

        std::future<SetOutputResponse> set_relay_state(uint8_t slot, uint8_t relay, uint8_t state)
        {
            return submit_([this, slot, relay, state] { return client_.set_relay_state(slot, relay, state); });
        }

        std::future<GetOutputResponse> get_digital_output_state(uint8_t slot,uint8_t output)
        {
            return submit_([this, slot, output] { return client_.get_digital_output_state(slot, output); });
        }

        std::future<SetOutputResponse> set_digital_output_state(uint8_t slot, uint8_t output, uint8_t state)
        {
            return submit_([this, slot, output, state] { return client_.set_digital_output_state(slot, output, state); });
        }

        std::future<GetPwmResponse> get_pwm_state(uint8_t slot, uint8_t pwm)
        {
            return submit_([this, slot, pwm] { return client_.get_pwm_state(slot, pwm); });
        }

        std::future<SetPwmResponse> set_pwm_state(uint8_t slot, uint8_t pwm, uint8_t duty_cycle)
        {
            return submit_([this, slot, pwm, duty_cycle] { return client_.set_pwm_state(slot, pwm, duty_cycle); });
        }

        std::future<INAData> get_ina_data()
        {
            return submit_([this] { return client_.get_ina_data(); });
        }

        std::future<ADCData> get_adc_data()
        {
            return submit_([this] { return client_.get_adc_data(); });
        }

        std::future<bool> set_i2c_config(uint8_t slot, uint32_t clock_frequency, uint8_t addressing_mode)
        {
            return submit_([this, slot, clock_frequency, addressing_mode] { return client_.set_i2c_config(slot, clock_frequency, addressing_mode); });
        }

        std::future<bool> set_i2c_write(uint8_t slot, uint16_t address, std::span<const uint8_t> data)
        {
            return submit_([this, slot, address, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_i2c_write(slot, address, bytes); });
        }

        std::future<CommunicationBytes> get_i2c_read(uint8_t slot, uint16_t address, uint16_t length)
        {
            return submit_([this, slot, address, length] { return client_.get_i2c_read(slot, address, length); });
        }

        std::future<bool> set_i2c_reg_write(uint8_t slot, uint16_t address, uint8_t reg, std::span<const uint8_t> data)
        {
            return submit_([this, slot, address, reg, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_i2c_reg_write(slot, address, reg, bytes); });
        }

        std::future<CommunicationBytes> get_i2c_reg_read(uint8_t slot, uint16_t address, uint8_t reg, uint16_t length)
        {
            return submit_([this, slot, address, reg, length] { return client_.get_i2c_reg_read(slot, address, reg, length); });
        }

        std::future<bool> set_spi_config(uint8_t slot, uint32_t frequency, uint8_t cpol, uint8_t cpha, uint8_t bit_order, uint8_t data_size)
        {
            return submit_([this, slot, frequency, cpol, cpha, bit_order, data_size] { return client_.set_spi_config(slot, frequency, cpol, cpha, bit_order, data_size); });
        }

        std::future<CommunicationBit> set_spi_transfer_byte(uint8_t slot, uint8_t data)
        {
            return submit_([this, slot, data] { return client_.set_spi_transfer_byte(slot, data); });
        }

        std::future<CommunicationBytes> set_spi_transfer_word(uint8_t slot, std::span<const uint8_t> data)
        {
            return submit_([this, slot, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_spi_transfer_word(slot, bytes); });
        }

        std::future<bool> set_uart_config(uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits)
        {
            return submit_([this, slot, baud_rate, data_bits, parity, stop_bits] { return client_.set_uart_config(slot, baud_rate, data_bits, parity, stop_bits); });
        }

        std::future<bool> set_uart_write(uint8_t slot, std::span<const uint8_t> data)
        {
            return submit_([this, slot, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_uart_write(slot, bytes); });
        }

        std::future<CommunicationBytes> get_uart_read(uint8_t slot)
        {
            return submit_([this, slot] { return client_.get_uart_read(slot); });
        }

        std::future<bool> set_rs232_config(uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits)
        {
            return submit_([this, slot, baud_rate, data_bits, parity, stop_bits] { return client_.set_rs232_config(slot, baud_rate, data_bits, parity, stop_bits); });
        }
        std::future<bool> set_rs232_write(uint8_t slot, std::span<const uint8_t> data)
        {
            return submit_([this, slot, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_rs232_write(slot, bytes); });
        }

        std::future<CommunicationBytes> get_rs232_read(uint8_t slot)
        {
            return submit_([this, slot] { return client_.get_rs232_read(slot); });
        }

        std::future<bool> set_rs485_config(uint8_t slot, uint32_t baud_rate, uint8_t data_bits, uint8_t parity, uint8_t stop_bits)
        {
            return submit_([this, slot, baud_rate, data_bits, parity, stop_bits] { return client_.set_rs485_config(slot, baud_rate, data_bits, parity, stop_bits); });
        }

        std::future<bool> set_rs485_write(uint8_t slot, std::span<const uint8_t> data)
        {
            return submit_([this, slot, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_rs485_write(slot, bytes); });
        }

        std::future<CommunicationBytes> get_rs485_read(uint8_t slot)
        {
            return submit_([this, slot] { return client_.get_rs485_read(slot); });
        }

        std::future<bool> set_can_config(uint8_t slot, uint32_t nominal_bitrate, uint32_t data_bitrate, uint8_t fd_enabled, uint8_t brs_enabled, uint8_t mode, uint8_t can_termination)
        {
            return submit_([this, slot, nominal_bitrate, data_bitrate, fd_enabled, brs_enabled, mode, can_termination] { return client_.set_can_config(slot, nominal_bitrate, data_bitrate, fd_enabled, brs_enabled, mode, can_termination); });
        }

        std::future<bool> set_can_std_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data)
        {
            return submit_([this, slot, id, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_can_std_send(slot, id, bytes); });
        }

        std::future<bool> set_can_fd_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data)
        {
            return submit_([this, slot, id, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_can_fd_send(slot, id, bytes); });
        }

        std::future<bool> set_can_ext_std_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data)
        {
            return submit_([this, slot, id, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_can_ext_std_send(slot, id, bytes); });
        }

        std::future<bool> set_can_ext_fd_send(uint8_t slot, uint32_t id, std::span<const uint8_t> data)
        {
            return submit_([this, slot, id, bytes = std::vector<uint8_t>(data.begin(), data.end())] { return client_.set_can_ext_fd_send(slot, id, bytes); });
        }

        std::future<CommunicationCAN> get_can_receive(uint8_t slot)
        {
            return submit_([this, slot] { return client_.get_can_receive(slot); });
        }

        std::future<bool> set_multipart_test(uint8_t slot)
        {
            return submit_([this, slot] { return client_.set_multipart_test(slot); });
        }
};