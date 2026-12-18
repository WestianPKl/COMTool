
#include <winsock2.h>

#include <array>
#include <cstdint>
#include <vector>
#include <span>
#include <iostream>
#include "core/serial_port.hpp"
#include "core/protocol.hpp"
#include "core/async_protocol.hpp"
#include "core/tcp_connection.hpp"
// #include "protocol/microdaq_protocol.hpp"
// #include "protocol/microdaq_client.hpp"
#include "protocol/async_microdaq_client.hpp"


int main()
{
    // SerialPort serial("COM4", 115200, 8);
    // TcpConnection connection("192.168.18.200", 5001, 1000);
    // AsyncProtocol protocol(connection);
    // protocol.connect();

    // std::array<uint8_t, 1024> buffer_array;
    // std::span<uint8_t> buffer_send(buffer_array);
    // ping(buffer_send, 0x01);

    // protocol.send_async(buffer_send);

    // std::this_thread::sleep_for(
    //     std::chrono::milliseconds(100)
    // );
    // uint8_t buffer_receive[1024] = {};
    // std::size_t bytes_read = 0;
    // protocol.receive_nonblocking(buffer_receive, bytes_read);
    // std::cout << "Bytes read: " << bytes_read << std::endl;
    // for (std::size_t i = 0; i < bytes_read; ++i) {
    //     std::cout << std::hex << static_cast<int>(buffer_receive[i]) << " ";
    // }
    // std::cout << std::dec << std::endl;

    // std::cout << "Starting TCP connection test..." << std::endl;
    // TcpConnection connection("192.168.18.200", 5001, 1000);
    // MicroDAQClient client(connection);
    // if (client.connect()) {
    //     std::cout << "Connected to the server." << std::endl;
    // } else {
    //     std::cout << "Failed to connect to the server." << std::endl;
    //     return 1;
    // }

    // try {
    //     const auto controller_info = client.get_controller_info();
    //     std::cout << "Controller Info: " << static_cast<int>(controller_info.card_type) << " " << controller_info.serial_number << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get controller info: " << e.what() << std::endl;
    // }

    // try {
    //     const auto cards_info = client.get_cards_info();
    //     std::cout << "Cards Info: " << cards_info.cards.size() << std::endl;
    //     for (const auto& card : cards_info.cards) {
    //         std::cout << "Card Type: " << static_cast<int>(card.card_type) << " Serial Number: " << card.serial_number << std::endl;
    //     }
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get cards info: " << e.what() << std::endl;
    // }

    // try {
    //     const auto ina_data = client.get_ina_data();
    //     std::cout << "INA Data: " << static_cast<double>(ina_data.current_a) << " " << static_cast<double>(ina_data.voltage_v) << " " << static_cast<double>(ina_data.power_w) << " " << static_cast<double>(ina_data.shunt_uv) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get INA data: " << e.what() << std::endl;
    // }

    // try {
    //     const auto adc_data = client.get_adc_data();
    //     std::cout << "ADC Data: " << static_cast<double>(adc_data.voltage_12V) << std::endl;
    //     std::cout << "ADC Data: " << static_cast<double>(adc_data.voltage_5V) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get ADC data: " << e.what() << std::endl;
    // }

    // try {
    //     if (client.ping()) {
    //         std::cout << "Ping successful." << std::endl;
    //     } else {
    //         std::cout << "Ping failed." << std::endl;
    //     }
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to ping: " << e.what() << std::endl;
    // }

    // try {
    //     const auto power_card_info = client.get_power_card_info();
    //     std::cout << "Power Card Info: " << static_cast<int>(power_card_info.card_type) << " " << power_card_info.serial_number << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get power card info: " << e.what() << std::endl;
    // }

    // try {
    //     const auto communication_state = client.get_communication_state(2);
    //     std::cout << "Communication State: " << static_cast<int>(communication_state.can_state) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get communication state: " << e.what() << std::endl;
    // }

    // try {
    //     const auto identify_result = client.identify(2);
    //     std::cout << "Identify Result: " << (identify_result ? "Success" : "Failure") << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to identify card: " << e.what() << std::endl;
    // }

    // try {
    //     const auto relay_state = client.get_relay_state(3, 1);
    //     std::cout << "Relay State: " << static_cast<int>(relay_state.output_state) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get relay state: " << e.what() << std::endl;
    // }

    // try {
    //     const auto relay_state = client.set_relay_state(3, 1, 0);
    //     std::cout << "Relay State: " << static_cast<int>(relay_state.output_state) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to set relay state: " << e.what() << std::endl;
    // }

    // try {
    //     const auto digital_output_state = client.get_digital_output_state(1, 1);
    //     std::cout << "Digital Output State: " << static_cast<int>(digital_output_state.output_state) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get digital output state: " << e.what() << std::endl;
    // }

    // try {
    //     const auto digital_output_state = client.set_digital_output_state(1, 1, 0);
    //     std::cout << "Digital Output State: " << static_cast<int>(digital_output_state.output_state) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to set digital output state: " << e.what() << std::endl;
    // }

    // try {
    //     const auto pwm_state = client.get_pwm_state(1, 1);
    //     std::cout << "PWM State: " << static_cast<int>(pwm_state.pwm_number) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get pwm state: " << e.what() << std::endl;
    // }

    // try {
    //     const auto pwm_state = client.set_pwm_state(1, 1, 0);
    //     std::cout << "PWM State: " << static_cast<int>(pwm_state.pwm_number) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to set pwm state: " << e.what() << std::endl;
    // }

    // try {
    //     const std::array<uint8_t, 3> rs232_payload = {0x01, 0x02, 0x03};
    //     const auto rs232_write = client.set_rs232_write(2, rs232_payload);
    //     std::cout << "RS232 Write: " << static_cast<int>(rs232_write) << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to set RS232 write: " << e.what() << std::endl;
    // }

    // try {
    //     const auto rs232_read = client.get_rs232_read(2);
    //     std::cout << "RS232 Read: " << rs232_read.bytes.size() << " bytes:";
    //     for (const auto byte : rs232_read.bytes) {
    //         std::cout << " " << static_cast<int>(byte);
    //     }
    //     std::cout << std::endl;
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to get RS232 read: " << e.what() << std::endl;
    // }

    // try {
    //     if (client.disconnect()) {
    //         std::cout << "Disconnected from the server." << std::endl;
    //     } else {
    //         std::cout << "Failed to disconnect from the server." << std::endl;
    //     }
    // } catch (const std::exception& e) {
    //     std::cout << "Failed to disconnect: " << e.what() << std::endl;
    // }

    std::cout << "Starting TCP connection test..." << std::endl;
    TcpConnection connection("192.168.18.200", 5001, 1000);
    AsyncMicroDAQClient client(connection);
    if (client.connect().get()) {
        std::cout << "Connected to the server." << std::endl;
    } else {
        std::cout << "Failed to connect to the server." << std::endl;
        return 1;
    }

    auto result1 = client.ping();
    auto result2 = client.ping();
    auto result3 = client.ping();
    auto result4 = client.get_controller_info();

    std::cout << result1.get() << '\n';
    std::cout << result2.get() << '\n';
    std::cout << result3.get() << '\n';
    std::cout << result4.get().serial_number << '\n';

    auto result5 = client.get_cards_info();
    
    CardsInfo cards_info = result5.get();
    std::cout << "Cards Info: " << cards_info.cards.size() << " cards" << std::endl;
    for (const auto& card : cards_info.cards) {
        std::cout << "Card SN: " << card.serial_number << ", Type: " << static_cast<int>(card.card_type) << std::endl;
    }


    auto result6 = client.get_power_card_info();
    CardInfo power_card_info = result6.get();
    std::cout << "Power Card SN: " << power_card_info.serial_number << ", Type: " << static_cast<int>(power_card_info.card_type) << std::endl;

    auto result7 = client.get_communication_state(2);
    std::cout << "Communication State for slot 2: " << result7.get().can_state << std::endl;

    auto result8 = client.identify(2);
    std::cout << "Identify result for slot 2: " << result8.get() << std::endl;

    auto result9 = client.get_relay_state(3, 1);
    std::cout << "Relay state for slot 3, relay 1: " << static_cast<int>(result9.get().output_state) << std::endl;

    auto result10a = client.set_relay_state(3, 1, 1);
    std::cout << "Set relay state for slot 3, relay 1 to 1: " << static_cast<int>(result10a.get().output_state) << std::endl;

    std::this_thread::sleep_for(
        std::chrono::milliseconds(1000)
    );

    auto result10b = client.set_relay_state(3, 1, 0);
    std::cout << "Set relay state for slot 3, relay 1 to 0: " << static_cast<int>(result10b.get().output_state) << std::endl;

    auto result11 = client.get_digital_output_state(1, 1);
    std::cout << "Digital output state for slot 1, output 1: " << static_cast<int>(result11.get().output_state) << std::endl;

    auto result12a = client.set_digital_output_state(1, 1, 1);
    std::cout << "Set digital output state for slot 1, output 1 to 1: " << static_cast<int>(result12a.get().output_state) << std::endl;

    std::this_thread::sleep_for(
        std::chrono::milliseconds(1000)
    );

    auto result12b = client.set_digital_output_state(1, 1, 0);
    std::cout << "Set digital output state for slot 1, output 1 to 0: " << static_cast<int>(result12b.get().output_state) << std::endl;

    auto result13 = client.get_pwm_state(1, 1);
    std::cout << "PWM state for slot 1, output 1: " << static_cast<int>(result13.get().pwm_number) << std::endl;

    auto result14 = client.set_pwm_state(1, 1, 0);
    std::cout << "Set PWM state for slot 1, output 1 to 0: " << static_cast<int>(result14.get().duty_cycle) << std::endl;

    const std::array<uint8_t, 3> rs232_payload = {0xFF, 0x22, 0x55};
    auto result15 = client.set_rs232_write(2, rs232_payload);
    auto result16 = client.get_rs232_read(2); 
    std::cout << "RS232 read for slot 2: ";
    for (const auto& byte : result16.get().bytes) {
        std::cout << static_cast<int>(byte) << " ";
    }
    std::cout << std::endl;

    try {
        if (client.disconnect().get()) {
            std::cout << "Disconnected from the server." << std::endl;
        } else {
            std::cout << "Failed to disconnect from the server." << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "Failed to disconnect: " << e.what() << std::endl;
    }



    return 0;
}