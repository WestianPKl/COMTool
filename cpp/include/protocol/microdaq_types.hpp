#pragma once

#include <span>
#include <cstdint>
#include <vector>

#define CAP_RELAY           (1UL << 0)
#define CAP_VOLTAGE         (1UL << 1)
#define CAP_CURRENT         (1UL << 2)
#define CAP_FREQUENCY       (1UL << 3)
#define CAP_DIGITAL_INPUT   (1UL << 4)
#define CAP_DIGITAL_OUTPUT  (1UL << 5)
#define CAP_PWM             (1UL << 6)
#define CAP_ANALOG_OUTPUT   (1UL << 7)
#define CAP_CAN             (1UL << 8)
#define CAP_CAN_FD          (1UL << 9)
#define CAP_LIN             (1UL << 10)
#define CAP_UART            (1UL << 11)
#define CAP_RS485           (1UL << 12)
#define CAP_RS232           (1UL << 13)
#define CAP_I2C             (1UL << 14)
#define CAP_SPI             (1UL << 15)

// DUT CAN states
#define COMM_CAN_ACTIVE    0U
#define COMM_CAN_WARNING   1U
#define COMM_CAN_PASSIVE   2U
#define COMM_CAN_BUS_OFF   3U

// Communication interface busy flags
#define COMM_UART_BUSY     (1U << 0)
#define COMM_RS232_BUSY    (1U << 1)
#define COMM_RS485_BUSY    (1U << 2)
#define COMM_LIN_BUSY      (1U << 3)
#define COMM_I2C_BUSY      (1U << 4)
#define COMM_SPI_BUSY      (1U << 5)
#define COMM_CAN_BUSY      (1U << 6)

// Communication interface error flags
#define COMM_UART_ERROR        (1U << 0)
#define COMM_RS232_ERROR       (1U << 1)
#define COMM_RS485_ERROR       (1U << 2)
#define COMM_LIN_ERROR         (1U << 3)
#define COMM_I2C_ERROR         (1U << 4)
#define COMM_SPI_ERROR         (1U << 5)
#define COMM_CAN_ERROR         (1U << 6)

struct RequestFrame
{
    uint8_t sequence;
    uint8_t command;
    std::span<const uint8_t> payload;
};

struct ResponseFrame
{
    uint8_t sequence;
    uint8_t command;
    uint8_t status;
    std::span<const uint8_t> payload;
};

struct FirmwareVersion
{
    uint8_t major{};
    uint8_t minor{};
    uint8_t patch{};
    uint16_t year{};
    uint8_t month{};
    uint8_t day{};
};

enum class CardType : uint16_t
{
    Power         = 0x0001,
    Switch        = 0x0002,
    Measurement   = 0x0003,
    Communication = 0x0004,
    Controller    = 0x0005,
    Output        = 0x0006
};

struct CardCapabilities
{
    uint32_t flags{};
    uint8_t relay_count{};
    uint8_t voltage_count{};
    uint8_t current_count{};
    uint8_t frequency_count{};
    uint8_t digital_input_count{};
    uint8_t digital_output_count{};
    uint8_t pwm_count{};
    uint8_t analog_output_count{};
    uint8_t can_count{};
    uint8_t can_fd_count{};
    uint8_t lin_count{};
    uint8_t uart_count{};
    uint8_t rs485_count{};
    uint8_t rs232_count{};
    uint8_t i2c_count{};
    uint8_t spi_count{};

    bool has_relay() const noexcept
    {
        return (flags & CAP_RELAY) != 0;
    }

    bool has_voltage() const noexcept
    {
        return (flags & CAP_VOLTAGE) != 0;
    }

    bool has_current() const noexcept
    {
        return (flags & CAP_CURRENT) != 0;
    }

    bool has_frequency() const noexcept
    {
        return (flags & CAP_FREQUENCY) != 0;
    }

    bool has_digital_input() const noexcept
    {
        return (flags & CAP_DIGITAL_INPUT) != 0;
    }

    bool has_digital_output() const noexcept
    {
        return (flags & CAP_DIGITAL_OUTPUT) != 0;
    }

    bool has_pwm() const noexcept
    {
        return (flags & CAP_PWM) != 0;
    }

    bool has_analog_output() const noexcept
    {
        return (flags & CAP_ANALOG_OUTPUT) != 0;
    }

    bool has_can() const noexcept
    {
        return (flags & CAP_CAN) != 0;
    }

    bool has_can_fd() const noexcept
    {
        return (flags & CAP_CAN_FD) != 0;
    }

    bool has_lin() const noexcept
    {
        return (flags & CAP_LIN) != 0;
    }

    bool has_uart() const noexcept
    {
        return (flags & CAP_UART) != 0;
    }

    bool has_rs485() const noexcept
    {
        return (flags & CAP_RS485) != 0;
    }

    bool has_rs232() const noexcept
    {
        return (flags & CAP_RS232) != 0;
    }

    bool has_i2c() const noexcept
    {
        return (flags & CAP_I2C) != 0;
    }

    bool has_spi() const noexcept
    {
        return (flags & CAP_SPI) != 0;
    }
};

struct ControllerInfo
{
    CardType card_type{};
    uint8_t hw_major{};
    uint8_t hw_minor{};
    uint16_t year{};
    uint8_t month{};
    uint8_t day{};
    uint32_t serial_number{};
    FirmwareVersion firmware_version{};
    uint8_t protocol_version_major{};
    uint8_t protocol_version_minor{};
    uint32_t service_uptime{};
    uint8_t slot_count{};
};

struct CardInfo
{
    uint8_t slot{};
    uint8_t detected{};
    uint8_t fault{};
    uint8_t identified{};
    CardType card_type{};
    uint8_t hw_major{};
    uint8_t hw_minor{};
    uint16_t year{};
    uint8_t month{};
    uint8_t day{};
    uint32_t serial_number{};
    FirmwareVersion firmware_version{};
    uint8_t protocol_version_major{};
    uint8_t protocol_version_minor{};
    uint32_t service_uptime{};
    CardCapabilities capabilities{};
};

struct CardsInfo
{
    std::vector<CardInfo> cards{};
};

struct CommunicationState
{
    uint8_t can_state{};
    uint8_t interface_status{};
    uint8_t error_flags{};

    bool is_can_active() const noexcept
    {
        return can_state == COMM_CAN_ACTIVE;
    }

    bool is_can_warning() const noexcept
    {
        return can_state == COMM_CAN_WARNING;
    }

    bool is_can_passive() const noexcept
    {
        return can_state == COMM_CAN_PASSIVE;
    }

    bool is_can_bus_off() const noexcept
    {
        return can_state == COMM_CAN_BUS_OFF;
    }

    bool is_uart_busy() const noexcept
    {
        return (interface_status & COMM_UART_BUSY) != 0;
    }

    bool is_rs232_busy() const noexcept
    {
        return (interface_status & COMM_RS232_BUSY) != 0;
    }

    bool is_rs485_busy() const noexcept
    {
        return (interface_status & COMM_RS485_BUSY) != 0;
    }

    bool is_lin_busy() const noexcept
    {
        return (interface_status & COMM_LIN_BUSY) != 0;
    }

    bool is_i2c_busy() const noexcept
    {
        return (interface_status & COMM_I2C_BUSY) != 0;
    }

    bool is_spi_busy() const noexcept
    {
        return (interface_status & COMM_SPI_BUSY) != 0;
    }

    bool is_can_busy() const noexcept
    {
        return (interface_status & COMM_CAN_BUSY) != 0;
    }

    bool has_uart_error() const noexcept
    {
        return (error_flags & COMM_UART_ERROR) != 0;
    }

    bool has_rs232_error() const noexcept
    {
        return (error_flags & COMM_RS232_ERROR) != 0;
    }

    bool has_rs485_error() const noexcept
    {
        return (error_flags & COMM_RS485_ERROR) != 0;
    }

    bool has_lin_error() const noexcept
    {
        return (error_flags & COMM_LIN_ERROR) != 0;
    }

    bool has_i2c_error() const noexcept
    {
        return (error_flags & COMM_I2C_ERROR) != 0;
    }

    bool has_spi_error() const noexcept
    {
        return (error_flags & COMM_SPI_ERROR) != 0;
    }

    bool has_can_error() const noexcept
    {
        return (error_flags & COMM_CAN_ERROR) != 0;
    }
};

struct GetOutputResponse
{
    uint8_t output_state{};
};

struct SetOutputResponse
{
    uint8_t card_slot{};
    uint8_t output_number{};
    uint8_t output_state{};
};

struct GetPwmResponse
{
    uint8_t pwm_number{};
};

struct SetPwmResponse
{
    uint8_t card_slot{};
    uint8_t pwm_number{};
    uint8_t duty_cycle{};
};

struct ADCData
{
    double voltage_in{};
    double voltage_12V{};
    double voltage_5V{};
    double voltage_3V3{};
};

struct INAData
{
    double current_a{};
    double voltage_v{};
    double power_w{};
    double shunt_uv{};
};

struct CommunicationBytes
{
    std::span<const uint8_t> bytes{};
};

struct CommunicationBit
{
    uint8_t bit{};
};

struct CommunicationCAN
{
    uint32_t can_id{};
    uint8_t flags{};
    uint8_t length{};
    std::span<const uint8_t> data{};

    bool is_extended() const noexcept;
    bool is_fd() const noexcept;
    bool is_brs() const noexcept;
};