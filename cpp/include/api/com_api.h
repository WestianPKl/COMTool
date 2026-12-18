
#pragma once

#include <winsock2.h>
#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32

#ifdef COMTOOL_BUILD
#define COMTOOL_API __declspec(dllexport)
#else
#define COMTOOL_API __declspec(dllimport)
#endif

#define COMTOOL_CALL __cdecl

#else

#define COMTOOL_API
#define COMTOOL_CALL

#endif

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct ComtoolContext* COMTOOL_HANDLE;

    COMTOOL_API COMTOOL_HANDLE COMTOOL_CALL comtool_create_serial(
        const char* port,
        uint32_t baud_rate,
        uint32_t timeout
    );

    COMTOOL_API COMTOOL_HANDLE COMTOOL_CALL comtool_create_tcp(
        const char* ip,
        uint32_t port,
        uint32_t timeout
    );

    COMTOOL_API COMTOOL_HANDLE COMTOOL_CALL comtool_create_serial_async(
        const char* port,
        uint32_t baud_rate,
        uint32_t timeout
    );

    COMTOOL_API COMTOOL_HANDLE COMTOOL_CALL comtool_create_tcp_async(
        const char* ip,
        uint32_t port,
        uint32_t timeout
    );

    COMTOOL_API int COMTOOL_CALL comtool_connect(
        COMTOOL_HANDLE handle
    );

    COMTOOL_API int COMTOOL_CALL comtool_disconnect(
        COMTOOL_HANDLE handle
    );

    COMTOOL_API int COMTOOL_CALL comtool_send(
        COMTOOL_HANDLE handle,
        const uint8_t* data,
        size_t length
    );

    COMTOOL_API int COMTOOL_CALL comtool_receive(
        COMTOOL_HANDLE handle,
        uint8_t* data,
        size_t length,
        size_t* bytes_read
    );
    
    COMTOOL_API int COMTOOL_CALL comtool_send_async(
        COMTOOL_HANDLE handle,
        const uint8_t* data,
        size_t length
    );

    COMTOOL_API int COMTOOL_CALL comtool_receive_nonblocking(
        COMTOOL_HANDLE handle,
        uint8_t* data,
        size_t length,
        size_t* bytes_read
    );

    COMTOOL_API int COMTOOL_CALL comtool_is_connected(
        COMTOOL_HANDLE handle
    );

    COMTOOL_API uint32_t COMTOOL_CALL comtool_get_last_error(
        COMTOOL_HANDLE handle
    );

    COMTOOL_API void COMTOOL_CALL comtool_destroy(
        COMTOOL_HANDLE handle
    );

    COMTOOL_API uint8_t COMTOOL_CALL comtool_crc8_atm(
        const uint8_t* data,
        size_t length
    );

    COMTOOL_API uint16_t COMTOOL_CALL comtool_crc16_ccitt(
        const uint8_t* data,
        size_t length
    );

    COMTOOL_API uint32_t COMTOOL_CALL comtool_crc32(
        const uint8_t* data,
        size_t length
    );

#ifdef __cplusplus
}
#endif
