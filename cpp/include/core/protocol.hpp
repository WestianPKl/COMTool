#pragma once

#include <cstdint>
#include <string>
#include <stdexcept>
#include <utility>
#include "core/i_communicator.hpp"

class Protocol
{
    private:
        ICommunicator* protocol_handler_;

    public:
        explicit Protocol(ICommunicator& handler) : protocol_handler_{&handler} {}

        bool connect()
        {
            return protocol_handler_->connect();
        }

        bool disconnect() { 
            return protocol_handler_->disconnect();
        }

        bool send(std::span<const uint8_t>data) { 
            if (!protocol_handler_->is_connected()) {
                throw std::runtime_error("Cannot send data when not connected");
            }
            return protocol_handler_->send(data); 
        }

        bool receive(std::span<uint8_t>data, size_t& bytes_read) { 
            if (!protocol_handler_->is_connected()) {
                throw std::runtime_error("Cannot receive data when not connected");
            }
            return protocol_handler_->receive(data, bytes_read); 
        }

        unsigned int get_last_error() const { 
            return protocol_handler_->get_last_error(); 
        }
         
        void set_protocol_handler(ICommunicator* handler) { 
            if (handler == nullptr) {
                throw std::invalid_argument("Invalid communicator");
            }

            if (protocol_handler_->is_connected()) {
                throw std::runtime_error("Cannot change protocol handler while connected");
            }

            protocol_handler_ = handler; 
        }
};