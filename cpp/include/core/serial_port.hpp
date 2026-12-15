#pragma once

#include <windows.h>
#include <cstdint>
#include <string>
#include <stdexcept>
#include <utility>
#include <atomic>
#include "core/i_communicator.hpp"
        
class SerialPort : public ICommunicator
{
    private:
        std::string port_;
        unsigned int baud_rate_;
        unsigned int timeout_;
        HANDLE handle_{INVALID_HANDLE_VALUE};
        std::atomic<DWORD> last_error_{0};

    public:
        explicit SerialPort(std::string port, unsigned int baud_rate, unsigned int timeout) : port_{port}, baud_rate_{baud_rate}, timeout_{timeout} {};
        // Destruktor
        ~SerialPort() override {
            if (is_connected()) {
                disconnect();
            }
        }
        // Blokujesz kopiowanie
        SerialPort(const SerialPort& other) = delete;
        SerialPort& operator=(const SerialPort& other) = delete;

        // Zezwalasz na kontrolowane przenoszenie
        SerialPort& operator=(SerialPort&& other)
        {
            if (this == &other) {
                return *this;
            }
            if (is_connected()) {
                if (!disconnect()) {
                    throw std::runtime_error("Cannot release serial port");
                }
            }
            baud_rate_ = other.baud_rate_;
            timeout_ = other.timeout_;
            port_ = std::move(other.port_);
            handle_ = other.handle_;
            last_error_ = other.last_error_.load();
            other.handle_ = INVALID_HANDLE_VALUE;
            return *this;
        }

        SerialPort(SerialPort&& other) noexcept
            : port_{std::move(other.port_)},
            baud_rate_{other.baud_rate_},
            timeout_{other.timeout_},
            handle_{other.handle_},
            last_error_{other.last_error_.load()}
        {
            other.handle_ = INVALID_HANDLE_VALUE;
        }
        

        bool connect() override;
        bool disconnect() override;
        bool send(std::span<const uint8_t>data) override;
        bool receive(std::span<uint8_t>data, size_t& bytes_read) override;
        bool is_connected() const override { return handle_ != INVALID_HANDLE_VALUE; }
        unsigned int get_last_error() const override
        {
            return last_error_.load();
        }

        void set_port(const std::string& port) { 
            if (is_connected()) {
                throw std::runtime_error("Cannot change port while connected");
            }
            port_ = port; 
        }
        void set_baud_rate(unsigned int baud_rate) { 
            if (is_connected()) {
                throw std::runtime_error("Cannot change baud rate while connected");
            }
            baud_rate_ = baud_rate; 
        }
        void set_timeout(unsigned int timeout) { 
            if (is_connected()) {
                throw std::runtime_error("Cannot change timeout while connected");
            }
            timeout_ = timeout; 
        }
    
        const std::string& get_port() const { return port_; }
        unsigned int get_baud_rate() const { return baud_rate_; }
        unsigned int get_timeout() const { return timeout_; }
};
