from pathlib import Path
import ctypes

current_path = Path(__file__).resolve().parent
dll_path = current_path / "COMTool.dll"

dll = ctypes.CDLL(str(dll_path))

dll.comtool_create_serial.argtypes = [
    ctypes.c_char_p,
    ctypes.c_uint32,
    ctypes.c_uint32,
]
dll.comtool_create_serial.restype = ctypes.c_void_p

dll.comtool_create_tcp.argtypes = [
    ctypes.c_char_p,
    ctypes.c_uint32,
    ctypes.c_uint32,
]
dll.comtool_create_tcp.restype = ctypes.c_void_p

dll.comtool_create_serial_async.argtypes = [
    ctypes.c_char_p,
    ctypes.c_uint32,
    ctypes.c_uint32,
]
dll.comtool_create_serial_async.restype = ctypes.c_void_p

dll.comtool_create_tcp_async.argtypes = [
    ctypes.c_char_p,
    ctypes.c_uint32,
    ctypes.c_uint32,
]
dll.comtool_create_tcp_async.restype = ctypes.c_void_p

dll.comtool_connect.argtypes = [
    ctypes.c_void_p,
]
dll.comtool_connect.restype = ctypes.c_int

dll.comtool_disconnect.argtypes = [
    ctypes.c_void_p,
]
dll.comtool_disconnect.restype = ctypes.c_int

dll.comtool_send.argtypes = [
    ctypes.c_void_p,
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_size_t,
]
dll.comtool_send.restype = ctypes.c_int

dll.comtool_receive.argtypes = [
    ctypes.c_void_p,
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_size_t,
    ctypes.POINTER(ctypes.c_size_t),
]
dll.comtool_receive.restype = ctypes.c_int

dll.comtool_send_async.argtypes = [
    ctypes.c_void_p,
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_size_t,
]
dll.comtool_send_async.restype = ctypes.c_int

dll.comtool_receive_nonblocking.argtypes = [
    ctypes.c_void_p,
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_size_t,
    ctypes.POINTER(ctypes.c_size_t),
]
dll.comtool_receive_nonblocking.restype = ctypes.c_int

dll.comtool_is_connected.argtypes = [
    ctypes.c_void_p,
]
dll.comtool_is_connected.restype = ctypes.c_int

dll.comtool_get_last_error.argtypes = [
    ctypes.c_void_p,
]
dll.comtool_get_last_error.restype = ctypes.c_uint32

dll.comtool_destroy.argtypes = [
    ctypes.c_void_p,
]
dll.comtool_destroy.restype = None

dll.comtool_crc8_atm.argtypes = [
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_size_t,
]
dll.comtool_crc8_atm.restype = ctypes.c_uint8

dll.comtool_crc16_ccitt.argtypes = [
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_size_t,
]
dll.comtool_crc16_ccitt.restype = ctypes.c_uint16

dll.comtool_crc32.argtypes = [
    ctypes.POINTER(ctypes.c_uint8),
    ctypes.c_size_t,
]
dll.comtool_crc32.restype = ctypes.c_uint32
