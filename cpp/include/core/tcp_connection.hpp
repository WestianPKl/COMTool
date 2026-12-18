#pragma once

#include <winsock2.h>
#include <ws2tcpip.h>
#include <cstdint>
#include <string>
#include <stdexcept>
#include <utility>
#include <atomic>
#include "core/i_communicator.hpp"
        
class TcpConnection : public ICommunicator
{
    private:
        std::string ip_;
        unsigned int port_{0};
        unsigned int timeout_{0};
        SOCKET socket_{INVALID_SOCKET};
        std::atomic<DWORD> last_error_{1000};

        enum class WaitMode
        {
            Read,
            Write
        };

        int wait_socket(WaitMode mode);

    public:
        explicit TcpConnection(std::string ip, unsigned int port, unsigned int timeout = 0) : ip_{std::move(ip)}, port_{port}, timeout_{timeout} {};

        ~TcpConnection() override {
            if (is_connected()) {
                disconnect();
            }
        }

        TcpConnection(const TcpConnection& other) = delete;
        TcpConnection& operator=(const TcpConnection& other) = delete;

        TcpConnection& operator=(TcpConnection&& other)
        {
            if (this == &other) {
                return *this;
            }
            if (is_connected()) {
                if (!disconnect()) {
                    throw std::runtime_error("Cannot release TCP connection");
                }
            }
            ip_ = std::move(other.ip_);
            port_ = other.port_;
            socket_ = other.socket_;
            timeout_ = other.timeout_;
            last_error_ = other.last_error_.load();
            other.socket_ = INVALID_SOCKET;
            return *this;
        }

        TcpConnection(TcpConnection&& other) noexcept
            : ip_{std::move(other.ip_)},
            port_{other.port_},
            timeout_{other.timeout_},
            socket_{other.socket_},
            last_error_{other.last_error_.load()}
        {
            other.socket_ = INVALID_SOCKET;
        }
        
        bool connect() override;
        bool disconnect() override;
        bool send(std::span<const uint8_t>data) override;
        bool receive(std::span<uint8_t>data, size_t& bytes_read) override;
        bool is_connected() const override { return socket_ != INVALID_SOCKET; }
        unsigned int get_last_error() const override
        {
            return last_error_.load();
        }

        void set_ip(const std::string& ip) { 
            if (is_connected()) {
                throw std::runtime_error("Cannot change IP while connected");
            }
            ip_ = ip; 
        }
    
        void set_port(unsigned int port) {
            if (is_connected()) {
                throw std::runtime_error("Cannot change port while connected");
            }
            port_ = port;
        }

        void set_timeout(unsigned int timeout) {
            if (is_connected()) {
                throw std::runtime_error("Cannot change timeout while connected");
            }
            timeout_ = timeout;
        }
    
        const std::string& get_ip() const { return ip_; }
        unsigned int get_port() const { return port_; }
        unsigned int get_timeout() const { return timeout_; }
};
