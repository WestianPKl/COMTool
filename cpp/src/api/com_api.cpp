#include <memory>
#include "api/com_api.h"
#include "core/i_communicator.hpp"
#include "core/serial_port.hpp"
#include "core/tcp_connection.hpp"
#include "core/async_protocol.hpp"
#include "protocol/support.hpp"


struct ComtoolContext
{
    std::unique_ptr<ICommunicator> communicator;
    std::unique_ptr<AsyncProtocol> async_protocol;
};

COMTOOL_API COMTOOL_HANDLE COMTOOL_CALL comtool_create_serial(
        const char* port,
        uint32_t baud_rate,
        uint32_t timeout
)
{
    try
    {
        if (!port || !*port) return nullptr;
        if (baud_rate == 0) return nullptr;
        if (timeout == 0) return nullptr;

        auto context = std::make_unique<ComtoolContext>();
        context->communicator = std::make_unique<SerialPort>(port, baud_rate, timeout);
        return context.release();
    } catch (...)
    {
        return nullptr;
    }
}

COMTOOL_API COMTOOL_HANDLE COMTOOL_CALL comtool_create_tcp(
        const char* ip,
        uint32_t port,
        uint32_t timeout
)
{
    try
    {
        if (!ip || !*ip) return nullptr;
        if (port == 0) return nullptr;
        if (timeout == 0) return nullptr;

        auto context = std::make_unique<ComtoolContext>();
        context->communicator = std::make_unique<TcpConnection>(ip, port, timeout);
        return context.release();
    } catch (...)
    {
        return nullptr;
    }
}

COMTOOL_API COMTOOL_HANDLE COMTOOL_CALL comtool_create_serial_async(
        const char* port,
        uint32_t baud_rate,
        uint32_t timeout
)
{
    try
    {
        if (!port || !*port) return nullptr;
        if (baud_rate == 0) return nullptr;
        if (timeout == 0) return nullptr;

        auto context = std::make_unique<ComtoolContext>();
        context->communicator = std::make_unique<SerialPort>(port, baud_rate, timeout);
        context->async_protocol = std::make_unique<AsyncProtocol>(
            *context->communicator
        );
        return context.release();
    } catch (...)
    {
        return nullptr;
    }
}

COMTOOL_API COMTOOL_HANDLE COMTOOL_CALL comtool_create_tcp_async(
        const char* ip,
        uint32_t port,
        uint32_t timeout
)
{
    try
    {
        if (!ip || !*ip) return nullptr;
        if (port == 0) return nullptr;
        if (timeout == 0) return nullptr;

        auto context = std::make_unique<ComtoolContext>();
        context->communicator = std::make_unique<TcpConnection>(ip, port, timeout);
        context->async_protocol = std::make_unique<AsyncProtocol>(
            *context->communicator
        );
        return context.release();
    } catch (...)
    {
        return nullptr;
    }
}

COMTOOL_API int COMTOOL_CALL comtool_connect(
    COMTOOL_HANDLE handle
)
{
    try
    {
        if (!handle) return -1;

        if (handle->communicator && !handle->async_protocol)
        {
            return handle->communicator->connect() ? 0 : -1;
        }
        else if (handle->async_protocol)
        {
            return handle->async_protocol->connect() ? 0 : -1;
        }
        return -1;
    } catch (...)
    {
        return -1;
    }
}

COMTOOL_API int COMTOOL_CALL comtool_disconnect(
    COMTOOL_HANDLE handle
)
{
    try
    {
        if (!handle) return -1;

        if (handle->communicator && !handle->async_protocol)
        {
            return handle->communicator->disconnect() ? 0 : -1;
        }
        else if (handle->async_protocol)
        {
            return handle->async_protocol->disconnect() ? 0 : -1;
        }
        return -1;
    } catch (...)
    {
        return -1;
    }
}

COMTOOL_API int COMTOOL_CALL comtool_send(
    COMTOOL_HANDLE handle,
    const uint8_t* data,
    size_t length
)
{
    try
    {
        if (!handle || !data || length == 0) return -1;
        
        if (handle->communicator && !handle->async_protocol)
        {
            std::span<const uint8_t> buffer(data, length);
            return handle->communicator->send(buffer) ? 0 : -1;
        }
        return -1;
    } catch (...)
    {
        return -1;
    }
}

COMTOOL_API int COMTOOL_CALL comtool_receive(
    COMTOOL_HANDLE handle,
    uint8_t* data,
    size_t length,
    size_t* bytes_read
)
{
    try
    {
        if (!bytes_read) return -1;

        *bytes_read = 0;

        if (!handle || !handle->communicator || handle->async_protocol || !data || length == 0) return -1;

        std::span<uint8_t> buffer(data, length);
        return handle->communicator->receive(buffer, *bytes_read) ? 0 : -1;
    } catch (...)
    {
        return -1;
    }
}

COMTOOL_API int COMTOOL_CALL comtool_send_async(
        COMTOOL_HANDLE handle,
        const uint8_t* data,
        size_t length
)
{
    try
    {
        if (!handle || !data || length == 0) return -1;

        if (handle->async_protocol)
        {
            std::span<const uint8_t> buffer(data, length);
            return handle->async_protocol->send_async(buffer) ? 0 : -1;
        }
        return -1;
    } catch (...)
    {
        return -1;
    }
};

COMTOOL_API int COMTOOL_CALL comtool_receive_nonblocking(
        COMTOOL_HANDLE handle,
        uint8_t* data,
        size_t length,
        size_t* bytes_read
)
{
    try
    {
        if (!bytes_read) return -1;

        *bytes_read = 0;

        if (!handle || !handle->async_protocol || !data || length == 0) return -1;

        std::span<uint8_t> buffer(data, length);
        return handle->async_protocol->receive_nonblocking(buffer, *bytes_read) ? 0 : -1;
    } catch (...)
    {
        return -1;
    }
};

COMTOOL_API int COMTOOL_CALL comtool_is_connected(
    COMTOOL_HANDLE handle
)
{
    try
    {
        if (!handle) return 0;

        if (handle->communicator)
        {
            return handle->communicator->is_connected() ? 1 : 0;
        }
        return 0;
    } catch (...)
    {
        return 0;
    }
}

COMTOOL_API uint32_t COMTOOL_CALL comtool_get_last_error(
    COMTOOL_HANDLE handle
)
{
    try
    {
        if (!handle) return 0;

        if (handle->communicator && !handle->async_protocol)
        {
            return handle->communicator->get_last_error();
        }
        else if (handle->async_protocol)
        {
            return handle->async_protocol->get_last_error();
        }
        return 0;
    } catch (...)
    {
        return 0;
    }
}

COMTOOL_API void COMTOOL_CALL comtool_destroy(
    COMTOOL_HANDLE handle
)
{
    delete handle;
}

COMTOOL_API uint8_t COMTOOL_CALL comtool_crc8_atm(
    const uint8_t* data,
    size_t length
)
{
    try
    {
        if (!data || length == 0) return -1;
        std::span<const uint8_t> buffer(data, length);
        return crc8_atm(buffer);
    } catch (...)
    {
        return -1;
    }
}

COMTOOL_API uint16_t COMTOOL_CALL comtool_crc16_ccitt(
    const uint8_t* data,
    size_t length
)
{
    try
    {
        if (!data || length == 0) return -1;
        std::span<const uint8_t> buffer(data, length);
        return crc16_ccitt(buffer);
    } catch (...)
    {
        return -1;
    }
}

COMTOOL_API uint32_t COMTOOL_CALL comtool_crc32(
    const uint8_t* data,
    size_t length
)
{
    try
    {
        if (!data || length == 0) return -1;
        std::span<const uint8_t> buffer(data, length);
        return crc32(buffer);
    } catch (...)
    {
        return -1;
    }
}