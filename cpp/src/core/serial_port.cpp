#include "core/serial_port.hpp"

bool SerialPort::connect()
{
    if (handle_ != INVALID_HANDLE_VALUE) {
        return false;
    }
    
    handle_ = CreateFileA(port_.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);

    if (handle_ == INVALID_HANDLE_VALUE) {
        last_error_ =GetLastError();
        return false;
    }

    DCB serial_params = {};
    serial_params.DCBlength = sizeof(DCB);

    if (!GetCommState(handle_, &serial_params)) {
        last_error_ = GetLastError();
        disconnect();
        return false;
    }

    serial_params.BaudRate = baud_rate_;
    serial_params.ByteSize = 8;
    serial_params.Parity = NOPARITY;
    serial_params.StopBits = ONESTOPBIT;
    serial_params.fBinary = TRUE;
    serial_params.fParity = FALSE;
    serial_params.fOutxCtsFlow = FALSE;
    serial_params.fOutxDsrFlow = FALSE;
    serial_params.fDsrSensitivity = FALSE;
    serial_params.fOutX = FALSE;
    serial_params.fInX = FALSE;
    serial_params.fNull = FALSE;
    serial_params.fRtsControl = RTS_CONTROL_DISABLE;
    serial_params.fDtrControl = DTR_CONTROL_DISABLE;

    if (!SetCommState(handle_, &serial_params)) {
        last_error_ = GetLastError();
        disconnect();
        return false;
    }

    COMMTIMEOUTS timeouts = {};
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = timeout_;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    timeouts.WriteTotalTimeoutConstant = timeout_;
    timeouts.WriteTotalTimeoutMultiplier = 0;
    if (!SetCommTimeouts(handle_, &timeouts)) {
        last_error_ = GetLastError();
        disconnect();
        return false;
    }

    return true;
}

bool SerialPort::disconnect()
{
    if (handle_ != INVALID_HANDLE_VALUE) {
        if(!CloseHandle(handle_))
        {
            return false;
        };
        handle_ = INVALID_HANDLE_VALUE;
    }

    return true;
}

bool SerialPort::send(std::span<const uint8_t> data)
{
    if (data.empty() || data.size() > MAXDWORD) {
        return false;
    }

    if (handle_ == INVALID_HANDLE_VALUE) {
        return false;
    }

    DWORD bytes_written;
    if (!WriteFile(handle_, data.data(), static_cast<DWORD>(data.size()), &bytes_written, nullptr)) {
        last_error_ = GetLastError();
        return false;
    }

    if (bytes_written != data.size()) {
        return false;
    }

    return true;
}

bool SerialPort::receive(std::span<uint8_t> data, size_t& bytes_read)
{
    bytes_read = 0;

    if (handle_ == INVALID_HANDLE_VALUE) {
        return false;
    }

    if (data.empty() || data.size() > MAXDWORD) {
        return false;
    }

    DWORD received = 0;

    if (!ReadFile(handle_, data.data(), static_cast<DWORD>(data.size()), &received, nullptr)) 
    {
        last_error_ = GetLastError();
        return false;
    }

    bytes_read = static_cast<size_t>(received);

    if (bytes_read == 0) {
        return false;
    }

    return true;
}