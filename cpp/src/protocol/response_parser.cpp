#include <stdexcept>
#include <string>
#include "protocol/support.hpp"
#include "protocol/microdaq_types.hpp"

#include <iostream>

bool ping_response(const ResponseFrame& response)
{
    if (response.command != CMD_PING)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() != 3)
        throw std::runtime_error("Invalid ping response length");

    if (response.payload[0] != 0x11)
        throw std::runtime_error("Invalid ping response header");
    
    if (response.payload[1] != 0x22)
        throw std::runtime_error("Invalid ping response header");

    if (response.payload[2] != 0x33)
        throw std::runtime_error("Invalid ping response header");
    
    return true;
}

ControllerInfo controller_info_response(const ResponseFrame& response)
{
    if (response.payload.size() != 26)
        throw std::runtime_error("Invalid controller info length");

    if (response.command != CMD_GET_CONTROLLER_INFO)
        throw std::runtime_error("Unexpected response command");

    ControllerInfo info{};
    uint16_t card_type = big_endian_decoder_16bit(response.payload.subspan(0, 2));
    info.card_type = static_cast<CardType>(card_type);
    info.hw_major = response.payload[2];
    info.hw_minor = response.payload[3];
    info.year = big_endian_decoder_16bit(response.payload.subspan(4, 2));
    info.month = response.payload[6];
    info.day = response.payload[7];
    info.serial_number = big_endian_decoder_32bit(response.payload.subspan(8, 4));
    info.firmware_version.major = response.payload[12];
    info.firmware_version.minor = response.payload[13];
    info.firmware_version.patch = response.payload[14];
    info.firmware_version.year = big_endian_decoder_16bit(response.payload.subspan(15, 2));
    info.firmware_version.month = response.payload[17];
    info.firmware_version.day = response.payload[18];
    info.protocol_version_major = response.payload[19];
    info.protocol_version_minor = response.payload[20];
    info.service_uptime = big_endian_decoder_32bit(response.payload.subspan(21, 4));
    info.slot_count = response.payload[25];

    return info;
}

static CardInfo parse_card_info(std::span<const uint8_t> payload)
{
    if (payload.size() != 47)
        throw std::runtime_error("Invalid card info length");

    CardInfo card{};
    card.detected = payload[0];
    card.fault = payload[1];
    card.identified = payload[2];
    uint16_t card_type = big_endian_decoder_16bit(payload.subspan(3, 2));
    card.card_type = static_cast<CardType>(card_type);
    card.hw_major = payload[5];
    card.hw_minor = payload[6];
    card.year = big_endian_decoder_16bit(payload.subspan(7, 2));
    card.month = payload[9];
    card.day = payload[10];
    card.serial_number = big_endian_decoder_32bit(payload.subspan(11, 4));
    card.firmware_version.major = payload[15];
    card.firmware_version.minor = payload[16];
    card.firmware_version.patch = payload[17];
    card.firmware_version.year = big_endian_decoder_16bit(payload.subspan(18, 2));
    card.firmware_version.month = payload[20];
    card.firmware_version.day = payload[21];
    card.protocol_version_major = payload[22];
    card.protocol_version_minor = payload[23];
    card.service_uptime = big_endian_decoder_32bit(payload.subspan(24, 4));
    CardCapabilities capabilities{
        .flags = big_endian_decoder_32bit(payload.subspan(28, 4)),
        .relay_count = payload[32],
        .voltage_count = payload[33],
        .current_count = payload[34],
        .frequency_count = payload[35],
        .digital_input_count = payload[36],
        .digital_output_count = payload[37],
        .pwm_count = payload[38],
        .analog_output_count = payload[39],
        .can_count = payload[40],
        .lin_count = payload[41],
        .uart_count = payload[42],
        .rs485_count = payload[43],
        .rs232_count = payload[44],
        .i2c_count = payload[45],
        .spi_count = payload[46]
    };
    card.capabilities = capabilities;

    return card;
}

CardsInfo cards_info_response(const ResponseFrame& response)
{
    CardsInfo cards_info{};

    if (response.command != CMD_GET_CARDS_INFO)
        throw std::runtime_error("Unexpected response command");

    const std::size_t card_info_size = 47;
    if (response.payload.size() % card_info_size != 0)
        throw std::runtime_error("Invalid cards info length");

    std::size_t card_count = response.payload.size() / card_info_size;
    cards_info.cards.reserve(card_count);

    for (std::size_t i = 0; i < card_count; ++i)
    {
        CardInfo card = parse_card_info(response.payload.subspan(i * card_info_size, card_info_size));
        card.slot = static_cast<uint8_t>(i + 1);
        cards_info.cards.push_back(card);
    }
    return cards_info;
}

CardInfo power_card_info_response(const ResponseFrame& response)
{
    if (response.command != CMD_GET_POWER_CARD_INFO)
        throw std::runtime_error("Unexpected response command");

    return parse_card_info(response.payload);
}

CommunicationState communication_status_response(const ResponseFrame& response)
{
    if (response.command != CMD_GET_COMM_STATUS)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() < 3)
        throw std::runtime_error("Invalid communication status payload size");

    CommunicationState status{};
    status.can_state = response.payload[0];
    status.interface_status = response.payload[1];
    status.error_flags = response.payload[2];

    return status;
}

bool identify_card_response(const ResponseFrame& response)
{
    if (response.command != CMD_IDENTIFY_CARD)
        throw std::runtime_error("Unexpected response command");

    return true;
}

GetOutputResponse get_output_response(const ResponseFrame& response)
{
    if (response.command != CMD_GET_RELAY && response.command != CMD_GET_DIGITAL_OUTPUT)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() != 1)
        throw std::runtime_error("Invalid relay response payload size");

    return GetOutputResponse{response.payload[0]};
}

SetOutputResponse set_output_response(const ResponseFrame& response)
{
    if (response.command != CMD_SET_RELAY && response.command != CMD_SET_DIGITAL_OUTPUT)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() != 3)
        throw std::runtime_error("Invalid set relay response payload size");

    return SetOutputResponse{response.payload[0], response.payload[1], response.payload[2]};
}

GetPwmResponse get_pwm_response(const ResponseFrame& response)
{
    if (response.command != CMD_GET_PWM)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() != 1)
        throw std::runtime_error("Invalid PWM response payload size");

    return GetPwmResponse{response.payload[0]};
}

SetPwmResponse set_pwm_response(const ResponseFrame& response)
{
    if (response.command != CMD_SET_PWM)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() != 3)
        throw std::runtime_error("Invalid set PWM response payload size");

    return SetPwmResponse{response.payload[0], response.payload[1], response.payload[2]};
}

ADCData adc_data_response(const ResponseFrame& response)
{
    if (response.command != CMD_GET_ADC_DATA)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() != 8)
        throw std::runtime_error("Invalid ADC response payload size");

    double voltage_in = static_cast<double>(big_endian_decoder_16bit(response.payload.subspan(0, 2))) / 1000.0;
    double voltage_12V = static_cast<double>(big_endian_decoder_16bit(response.payload.subspan(2, 2))) / 1000.0;
    double voltage_5V = static_cast<double>(big_endian_decoder_16bit(response.payload.subspan(4, 2))) / 1000.0;
    double voltage_3V3 = static_cast<double>(big_endian_decoder_16bit(response.payload.subspan(6, 2))) / 1000.0;

    return ADCData{
        voltage_in,
        voltage_12V,
        voltage_5V,
        voltage_3V3
    };
}

INAData ina_data_response(const ResponseFrame& response)
{
    if (response.command != CMD_GET_INA_DATA)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() != 16)
        throw std::runtime_error("Invalid INA response payload size");

    const auto raw_current = big_endian_decoder_32bit(response.payload.subspan(0, 4));
    const auto raw_voltage = big_endian_decoder_32bit(response.payload.subspan(4, 4));
    const auto raw_power = big_endian_decoder_32bit(response.payload.subspan(8, 4));
    const auto raw_shunt = big_endian_decoder_32bit(response.payload.subspan(12, 4));


    const auto current_a = static_cast<int32_t>(raw_current) / 1000.0;
    const auto voltage_v = static_cast<int32_t>(raw_voltage) / 1000.0;
    const auto power_w = static_cast<int32_t>(raw_power) / 1000.0;
    const auto shunt_uv = static_cast<int32_t>(raw_shunt) / 10.0;

    return INAData{
        current_a,
        voltage_v,
        power_w,
        shunt_uv
    };
}

bool communication_config_response(const ResponseFrame& response)
{
    if (response.command != CMD_I2C_CONFIG && response.command != CMD_I2C_WRITE && response.command != CMD_I2C_REG_WRITE && response.command != CMD_SPI_CONFIG && response.command != CMD_UART_CONFIG && response.command != CMD_UART_WRITE && response.command != CMD_RS232_CONFIG && response.command != CMD_RS232_WRITE && response.command != CMD_RS485_CONFIG && response.command != CMD_RS485_WRITE && response.command != CMD_CAN_CONFIG && response.command != CMD_CAN_STD_SEND && response.command != CMD_CAN_FD_SEND && response.command != CMD_CAN_EXT_STD_SEND && response.command != CMD_CAN_EXT_FD_SEND)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() != 0)
        throw std::runtime_error("Invalid communication config response payload size");

    return true;
}

CommunicationBytes communication_bytes_response(const ResponseFrame& response)
{
    if (response.command != CMD_I2C_READ && response.command != CMD_I2C_REG_READ && response.command != CMD_SPI_TRANSFER_WORD && response.command != CMD_UART_READ && response.command != CMD_RS232_READ && response.command != CMD_RS485_READ)
        throw std::runtime_error("Unexpected response command");

    return CommunicationBytes{
        response.payload
    };
}

CommunicationBit communication_bit_response(const ResponseFrame& response)
{
    if (response.command != CMD_SPI_TRANSFER_BYTE)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.size() != 1)
        throw std::runtime_error("Payload size is not 1 for SPI transfer byte response");

    return CommunicationBit{
        response.payload[0]
    };
}

CommunicationCAN communication_can_response(const ResponseFrame& response)
{
    if (response.command != CMD_CAN_RECEIVE)
        throw std::runtime_error("Unexpected response command");

    if (response.payload.empty())
        throw std::runtime_error("Payload is empty for CAN response");

    if (response.payload.size() < 6)
        throw std::runtime_error("Payload too short for CAN response");

    return CommunicationCAN{
        static_cast<uint32_t>(response.payload[0] << 24 | response.payload[1] << 16 | response.payload[2] << 8 | response.payload[3]),
        response.payload[4],
        response.payload[5],
        response.payload.subspan(6)
    };
}

ResponseFrame parse_response(std::span<const uint8_t> buffer)
{
    ResponseFrame response{};

    if (buffer.empty())
        throw std::runtime_error("Buffer is empty");
    
    if (buffer.size() < 8)
        throw std::runtime_error("Buffer is too small");

    if (buffer[0] != MAGIC)
        throw std::runtime_error("Invalid magic byte");

    uint16_t length = static_cast<uint16_t>(buffer[1] << 8 | buffer[2]);
    const std::size_t expected_length = std::size_t{8} + length;
    if (buffer.size() < expected_length)
        throw std::runtime_error("Buffer is smaller than expected length");

    uint16_t crc = static_cast<uint16_t>(buffer[expected_length - 2] << 8 | buffer[expected_length - 1]);
    uint16_t calculated_crc = crc16_ccitt(buffer.subspan(1, expected_length - 3));

    if (crc != calculated_crc)
        throw std::runtime_error("CRC check failed");

    response.sequence = buffer[3];
    response.command = buffer[4];
    response.status = buffer[5];
    std::span<const uint8_t> payload = buffer.subspan(6, length);

    if (length != payload.size())
        throw std::runtime_error("Length mismatch with payload size");

    std::cout << "Parsing response with sequence: " << static_cast<int>(response.sequence)
              << ", command: " << static_cast<int>(response.command)
              << ", status: " << static_cast<int>(response.status)
              << ", payload length: " << payload.size() << std::endl;

    if (response.status != COMM_STATUS_OK)
        throw std::runtime_error("Communication status not OK");

    response.payload = payload;

    return response;
}

