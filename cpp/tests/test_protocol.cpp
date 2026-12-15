#include <gtest/gtest.h>
#include <stdexcept>
#include <chrono>
#include "core/protocol.hpp"
#include "fakes/fake_communicator.hpp"

class ProtocolTest: public ::testing::Test
{
    protected:
        FakeCommunicator fake;
        Protocol protocol{fake};
};

TEST_F(ProtocolTest, ConnectSuccess)
{
    EXPECT_TRUE(protocol.connect());
    EXPECT_TRUE(fake.is_connected());
    EXPECT_EQ(fake.connect_calls, 1U);
}

TEST_F(ProtocolTest, ConnectFailure)
{
    fake.connect_result = false;

    EXPECT_FALSE(protocol.connect());
    EXPECT_FALSE(fake.is_connected());
    EXPECT_EQ(fake.connect_calls, 1U);
}

TEST_F(ProtocolTest, Disconnect)
{
    ASSERT_TRUE(protocol.connect());

    EXPECT_TRUE(protocol.disconnect());
    EXPECT_FALSE(fake.is_connected());
    EXPECT_EQ(fake.disconnect_calls, 1U);
}

TEST_F(ProtocolTest, DisconnectWithoutConnect)
{
    EXPECT_TRUE(protocol.disconnect());
    EXPECT_FALSE(fake.is_connected());
    EXPECT_EQ(fake.disconnect_calls, 1U);
}

TEST_F(ProtocolTest, GetLastError)
{
    fake.last_error = 123U;

    EXPECT_EQ(protocol.get_last_error(), 123U);
}

TEST_F(ProtocolTest, ChangeHandlerSuccess)
{
    // Arrange
    FakeCommunicator fake2;

    // Act
    ASSERT_NO_THROW(protocol.set_protocol_handler(&fake2));
    ASSERT_TRUE(protocol.connect());

    // Assert
    EXPECT_FALSE(fake.is_connected());
    EXPECT_TRUE(fake2.is_connected());

    EXPECT_EQ(fake.connect_calls, 0U);
    EXPECT_EQ(fake2.connect_calls, 1U);
}

TEST_F(ProtocolTest, ChangeHandlerWhileConnected)
{
    // Arrange
    protocol.connect();

    // Act & Assert
    FakeCommunicator fake2;
    EXPECT_THROW(protocol.set_protocol_handler(&fake2), std::runtime_error);
}

TEST_F(ProtocolTest, RejectNullHandlerPreservesHandler)
{
    // Act & Assert
    EXPECT_THROW(protocol.set_protocol_handler(nullptr), std::invalid_argument);
    EXPECT_TRUE(protocol.connect());
    EXPECT_TRUE(fake.is_connected());
    EXPECT_EQ(fake.connect_calls, 1U);
}

TEST_F(ProtocolTest, SendSuccess)
{
    // Arrange
    ASSERT_TRUE(protocol.connect());
    const std::vector<uint8_t> data = {0x01, 0xFA, 0xB1, 0xCC, 0xFF};

    // Act
    bool result = protocol.send(data);

    // Assert
    EXPECT_TRUE(result);
    EXPECT_EQ(fake.send_calls, 1U);
    EXPECT_EQ(fake.tx_data, data);
}

TEST_F(ProtocolTest, SendWithoutConnection)
{
    // Act
    uint8_t buffer_send[] = {0x01, 0xFA, 0xB1, 0xCC, 0xFF};

    // Assert
    EXPECT_THROW(protocol.send(buffer_send), std::runtime_error);
    EXPECT_EQ(fake.send_calls, 0U);
    EXPECT_TRUE(fake.tx_data.empty());
}

TEST_F(ProtocolTest, SendFailure)
{
    // Arrange
    protocol.connect();

    // Act
    uint8_t buffer_send[1] = {0xAA};
    fake.send_result = false;
    int result = protocol.send(buffer_send);
    // Assert
    EXPECT_FALSE(result);
    EXPECT_EQ(fake.send_calls, 1U);
    EXPECT_TRUE(fake.tx_data.empty());
}

TEST_F(ProtocolTest, ReceiveSuccess)
{
    // Arrange
    ASSERT_TRUE(protocol.connect());

    const std::vector<uint8_t> expected = {0x01, 0xFA, 0xB1, 0xCC, 0xFF};
    fake.rx_data = expected;

    std::vector<uint8_t> buffer(5);
    size_t bytes_read = 0U;

    // Act
    bool result = protocol.receive(buffer, bytes_read);

    // Assert
    EXPECT_TRUE(result);
    EXPECT_EQ(bytes_read, expected.size());
    EXPECT_EQ(fake.receive_calls, 1U);
    EXPECT_EQ(buffer, expected);
}

TEST_F(ProtocolTest, ReceiveFailure)
{
    // Arrange
    protocol.connect();

    fake.receive_result = false;
    // Act
    uint8_t buffer_receive[5];
    size_t bytes_read = 5;
    int result = protocol.receive(buffer_receive, bytes_read);

    // Assert
    EXPECT_FALSE(result);
}

TEST_F(ProtocolTest, ReceiveWithoutConnection)
{
    // Act
    uint8_t buffer_receive[5];
    size_t bytes_read = 0;

    // Assert
    EXPECT_THROW(protocol.receive(buffer_receive, bytes_read), std::runtime_error);
}