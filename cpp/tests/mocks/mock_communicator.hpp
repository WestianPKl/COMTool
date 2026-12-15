#pragma once

#include <gmock/gmock.h>
#include "core/i_communicator.hpp"

class MockCommunicator : public ICommunicator
{
public:
    MOCK_METHOD(bool, is_connected, (), (const, override));
    MOCK_METHOD(bool, connect, (), (override));
    MOCK_METHOD(bool, disconnect, (), (override));
    MOCK_METHOD(bool, send, (std::span<const uint8_t>), (override));
    MOCK_METHOD(bool, receive, (std::span<uint8_t>, size_t&), (override));
    MOCK_METHOD(unsigned int, get_last_error,
                (), (const, override));
};