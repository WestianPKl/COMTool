import koffi from 'koffi'
import { app } from 'electron'
import { join } from 'node:path'

const dllPath = app.isPackaged
  ? join(process.resourcesPath, 'COMTool.dll')
  : join(app.getAppPath(), 'resources', 'COMTool.dll')

const dll = koffi.load(dllPath)

export const createSerial = dll.func('void* comtool_create_serial(const char*, uint32_t, uint32_t)')
export const createSerialAsync = dll.func(
  'void* comtool_create_serial_async(const char*, uint32_t, uint32_t)'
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
