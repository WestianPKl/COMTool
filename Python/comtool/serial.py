from ._native import dll
import ctypes


class Serial:
    def __init__(self, port: str, baudrate: int, timeout: int):
        self._handle = dll.comtool_create_serial(
            port.encode("utf-8"), baudrate, timeout
        )
        if not self._handle:
            raise RuntimeError("Cannot create serial context")

    def connect(self) -> int:
        return dll.comtool_connect(self._handle)

    def disconnect(self) -> int:
        return dll.comtool_disconnect(self._handle)

    def send(self, data: bytes) -> int:
        buffer = (ctypes.c_uint8 * len(data)).from_buffer_copy(data)
        return dll.comtool_send(self._handle, buffer, len(buffer))

    def receive(self, buffer: bytearray) -> tuple[int, int]:
        received_size = ctypes.c_size_t(0)
        native_buffer = (ctypes.c_uint8 * len(buffer)).from_buffer(buffer)
        result = dll.comtool_receive(
            self._handle, native_buffer, len(buffer), ctypes.byref(received_size)
        )
        return result, received_size.value

    def is_connected(self) -> int:
        return dll.comtool_is_connected(self._handle)

    def get_last_error(self) -> int:
        return dll.comtool_get_last_error(self._handle)

    def close(self) -> None:
        if getattr(self, "_handle", None):
            dll.comtool_destroy(self._handle)
            self._handle = None

    @property
    def handle(self) -> int:
        return self._handle

    def __del__(self):
        self.close()

    def __enter__(self):
        return self

    def __exit__(self, exc_type, exc_value, traceback):
        self.close()


class AsyncSerial:
    def __init__(self, port: str, baudrate: int, timeout: int):
        self._handle = dll.comtool_create_serial_async(
            port.encode("utf-8"), baudrate, timeout
        )
        if not self._handle:
            raise RuntimeError("Cannot create serial context")

    def connect(self) -> int:
        return dll.comtool_connect(self._handle)

    def disconnect(self) -> int:
        return dll.comtool_disconnect(self._handle)

    def send_async(self, data: bytes) -> int:
        buffer = (ctypes.c_uint8 * len(data)).from_buffer_copy(data)
        return dll.comtool_send_async(self._handle, buffer, len(buffer))

    def receive_nonblocking(self, buffer: bytearray) -> tuple[int, int]:
        received_size = ctypes.c_size_t(0)
        native_buffer = (ctypes.c_uint8 * len(buffer)).from_buffer(buffer)
        result = dll.comtool_receive_nonblocking(
            self._handle, native_buffer, len(buffer), ctypes.byref(received_size)
        )
        return result, received_size.value

    def is_connected(self) -> int:
        return dll.comtool_is_connected(self._handle)

    def get_last_error(self) -> int:
        return dll.comtool_get_last_error(self._handle)

    def close(self) -> None:
        if getattr(self, "_handle", None):
            dll.comtool_destroy(self._handle)
            self._handle = None

    @property
    def handle(self) -> int:
        return self._handle

    def __del__(self):
        self.close()

    def __enter__(self):
        return self

    def __exit__(self, exc_type, exc_value, traceback):
        self.close()
