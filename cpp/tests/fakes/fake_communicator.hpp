#pragma once

#include <vector>
#include <algorithm>
#include "core/i_communicator.hpp"

class FakeCommunicator : public ICommunicator
{
private:
    bool connected_ = false;

public:
    bool connect_result = true;
    unsigned int last_error = 0U;

    unsigned int connect_calls = 0U;
    unsigned int disconnect_calls = 0U;

    bool send_result = true;
    bool receive_result = true;
    bool disconnect_result = true;

    unsigned int send_calls = 0U;
    unsigned int receive_calls = 0U;

    std::vector<uint8_t> tx_data;
    std::vector<uint8_t> rx_data;

    bool is_connected() const override
    {
        return connected_;
    }

    bool connect() override
    {
        ++connect_calls;

        connected_ = connect_result;

        return connect_result;
    }

    bool disconnect() override
    {
        ++disconnect_calls;

        if (!disconnect_result) {
            return false;
        }

        connected_ = false;

        return true;
    }

    bool send(std::span<const uint8_t> data) override
    {
        ++send_calls;

        if (!send_result) {
            return false;
        }

        tx_data.insert(tx_data.end(), data.begin(), data.end());

        return true;
    }

    bool receive(std::span<uint8_t> data, size_t& bytes_read) override
    {
        ++receive_calls;
        bytes_read = 0U;

        if (!receive_result) {
            return false;
        }

        bytes_read = std::min(data.size(), rx_data.size());
        std::copy_n(rx_data.begin(), bytes_read, data.begin());

        return true;
    }

    unsigned int get_last_error() const override
    {
        return last_error;
    }
};