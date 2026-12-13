#pragma once

#include <span>
#include <cstdint>
#include <cstddef>

class ICommunicator
{
    public:
        virtual ~ICommunicator() = default;
        virtual bool is_connected() const = 0;
        virtual bool connect() = 0;
        virtual bool disconnect() = 0;
        virtual bool send(std::span<const uint8_t> data) = 0;
        virtual bool receive(std::span<uint8_t> data, size_t& bytes_read) = 0;
        virtual unsigned int get_last_error() const = 0;
};
