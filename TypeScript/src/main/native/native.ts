import koffi from 'koffi'
import { app } from 'electron'
import { join } from 'node:path'

const dllPath = app.isPackaged
  ? join(process.resourcesPath, 'COMTool.dll')
  : join(app.getAppPath(), 'resources', 'COMTool.dll')

const dll = koffi.load(dllPath)

export const createSerial = dll.func('void* comtool_create_serial(const char*, uint32_t, uint32_t)')
export const createTcp = dll.func('void* comtool_create_tcp(const char*, uint32_t, uint32_t)')
export const createSerialAsync = dll.func(
  'void* comtool_create_serial_async(const char*, uint32_t, uint32_t)'
)
export const createTcpAsync = dll.func(
  'void* comtool_create_tcp_async(const char*, uint32_t, uint32_t)'
)

export const connect = dll.func('int comtool_connect(void*)')
export const disconnect = dll.func('int comtool_disconnect(void*)')

export const send = dll.func('int comtool_send(void*, const uint8_t*, size_t)')
export const receive = dll.func('int comtool_receive(void*, uint8_t*, size_t, _Out_ size_t*)')

export const sendAsync = dll.func('int comtool_send_async(void*, const uint8_t*, size_t)')
export const receiveNonblocking = dll.func(
  'int comtool_receive_nonblocking(void*, uint8_t*, size_t, _Out_ size_t*)'
)

export const isConnected = dll.func('int comtool_is_connected(void*)')
export const getLastError = dll.func('uint32_t comtool_get_last_error(void*)')

export const destroy = dll.func('void comtool_destroy(void*)')

export const crc8_atm = dll.func('uint8_t comtool_crc8_atm(const uint8_t*, size_t)')
export const crc16_ccitt = dll.func('uint16_t comtool_crc16_ccitt(const uint8_t*, size_t)')
export const crc32 = dll.func('uint32_t comtool_crc32(const uint8_t*, size_t)')
