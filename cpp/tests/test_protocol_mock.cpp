#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "core/protocol.hpp"
#include "mocks/mock_communicator.hpp"

using namespace ::testing;

class ProtocolMockTest : public Test
{
protected:
    MockCommunicator mock;
    Protocol protocol{mock};
};

TEST_F(ProtocolMockTest, ConnectSuccess)
{
    // Arrange
    EXPECT_CALL(mock, connect())
        .Times(1)
        .WillOnce(Return(true));

    // Act & Assert
    EXPECT_TRUE(protocol.connect());
}

TEST_F(ProtocolMockTest, ConnectFailure)
{
    EXPECT_CALL(mock, connect())
        .Times(1)
        .WillOnce(Return(false));

    EXPECT_FALSE(protocol.connect());
}

TEST_F(ProtocolMockTest, DisconnectSuccess)
{
    EXPECT_CALL(mock, disconnect())
        .Times(1)
        .WillOnce(Return(true));

    EXPECT_TRUE(protocol.disconnect());
}

TEST_F(ProtocolMockTest, DisconnectFailure)
{
    EXPECT_CALL(mock, disconnect())
        .Times(1)
        .WillOnce(Return(false));

    EXPECT_FALSE(protocol.disconnect());
}

TEST_F(ProtocolMockTest, GetLastError)
{
    EXPECT_CALL(mock, get_last_error())
        .Times(1)
        .WillOnce(Return(123U));

    EXPECT_EQ(protocol.get_last_error(), 123U);
}

TEST_F(ProtocolMockTest, ChangeHandlerSuccess)
{
    MockCommunicator mock2;

    EXPECT_CALL(mock, is_connected())
        .WillOnce(Return(false));
    EXPECT_CALL(mock2, connect())
        .WillOnce(Return(true));

    protocol.set_protocol_handler(&mock2);
    EXPECT_TRUE(protocol.connect());
}

TEST_F(ProtocolMockTest, ChangeHandlerWhileConnected)
{
    MockCommunicator mock2;

    EXPECT_CALL(mock, is_connected())
        .WillOnce(Return(true));
    EXPECT_CALL(mock, connect())
        .WillOnce(Return(true));
    EXPECT_CALL(mock2, connect())
        .Times(0);

    EXPECT_THROW(
        protocol.set_protocol_handler(&mock2),
        std::runtime_error
    );

    EXPECT_TRUE(protocol.connect());
}

TEST_F(ProtocolMockTest, SendSuccess)
{
    uint8_t buffer[] = {0x01, 0xFA, 0xB1, 0xCC, 0xFF};

    EXPECT_CALL(mock, is_connected())
        .WillOnce(Return(true));

    EXPECT_CALL(mock, send(
        ElementsAre(0x01, 0xFA, 0xB1, 0xCC, 0xFF)
    ))
        .Times(1)
        .WillOnce(Return(true));

    EXPECT_TRUE(protocol.send(buffer));
}

TEST_F(ProtocolMockTest, SendFailure)
{
    uint8_t buffer[] = {0x01, 0xFA, 0xB1, 0xCC, 0xFF};

    EXPECT_CALL(mock, is_connected())
        .WillOnce(Return(true));

    EXPECT_CALL(mock, send(
        ElementsAre(0x01, 0xFA, 0xB1, 0xCC, 0xFF)
    ))
        .Times(1)
        .WillOnce(Return(false));

    EXPECT_FALSE(protocol.send(buffer));
}

TEST_F(ProtocolMockTest, SendWithoutConnection)
{
    uint8_t buffer[] = {0x01, 0x02};

    EXPECT_CALL(mock, is_connected())
        .WillOnce(Return(false));

    EXPECT_CALL(mock, send(_))
        .Times(0);

    EXPECT_THROW(
        protocol.send(buffer),
        std::runtime_error
    );
}

TEST_F(ProtocolMockTest, ReceiveSuccess)
{
    uint8_t buffer[5];
    size_t received_size = 0;

    EXPECT_CALL(mock, is_connected())
        .WillOnce(Return(true));

    EXPECT_CALL(mock, receive(_, _))
        .Times(1)
        .WillOnce(DoAll(
            SetArgReferee<1>(5),
            Return(true)
        ));

    EXPECT_TRUE(protocol.receive(buffer, received_size));
    EXPECT_EQ(received_size, 5);
}

TEST_F(ProtocolMockTest, ReceiveFailure)
{
    uint8_t buffer[5];
    size_t received_size = 0;

    EXPECT_CALL(mock, is_connected())
        .WillOnce(Return(true));

    EXPECT_CALL(mock, receive(_, _))
        .Times(1)
        .WillOnce(Return(false));

    EXPECT_FALSE(protocol.receive(buffer, received_size));
}

TEST_F(ProtocolMockTest, ReceiveWithoutConnection)
{
    uint8_t buffer[5];
    size_t received_size = 0;

    EXPECT_CALL(mock, is_connected())
        .WillOnce(Return(false));

    EXPECT_CALL(mock, receive(_, _))
        .Times(0);

    EXPECT_THROW(
        protocol.receive(buffer, received_size),
        std::runtime_error
    );
}

TEST_F(ProtocolMockTest, CommunicationSequence)
{
    InSequence sequence;

    uint8_t buffer[] = {0xAA};

    EXPECT_CALL(mock, connect())
        .WillOnce(Return(true));

    EXPECT_CALL(mock, is_connected())
        .WillOnce(Return(true));

    EXPECT_CALL(mock, send(ElementsAre(0xAA)))
        .WillOnce(Return(true));

    EXPECT_CALL(mock, disconnect())
        .WillOnce(Return(true));

    ASSERT_TRUE(protocol.connect());
    EXPECT_TRUE(protocol.send(buffer));
    EXPECT_TRUE(protocol.disconnect());
}

