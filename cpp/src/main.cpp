#include <vector>
#include <iostream>
#include "core/serial_port.hpp"
#include "core/protocol.hpp"
#include "core/async_protocol.hpp"

int main()
{
    SerialPort serial("COM4", 115200, 8);

    AsyncProtocol protocol(serial);
    protocol.connect();

    uint8_t buffer_send[] = {0x01, 0xFA, 0xB1, 0xCC, 0xFF}; // 1, 250, 177, 204, 255
    protocol.send_async(buffer_send);
    protocol.send_async(buffer_send);
    protocol.send_async(buffer_send);
    protocol.send_async(buffer_send);
    protocol.send_async(buffer_send);
    protocol.send_async(buffer_send);
    protocol.send_async(buffer_send);
    protocol.send_async(buffer_send);
    protocol.send_async(buffer_send);
    protocol.send_async(buffer_send);

    std::this_thread::sleep_for(
        std::chrono::milliseconds(100)
    );
    uint8_t buffer_receive[1024] = {};
    std::size_t bytes_read = 0;
    protocol.receive_nonblocking(buffer_receive, bytes_read);

    return 0;
}