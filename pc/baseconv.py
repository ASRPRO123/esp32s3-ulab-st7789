import ctypes
from pathlib import Path

__all__ = ["load", "convert", "BaseConvError"]

_ERRORS = {
    -1: "invalid argument or base out of range",
    -2: "allocation failure or value overflow",
    -3: "invalid digit for source base",
    -4: "conversion failed",
}

_lib = None


def load(dll_path=None):
    global _lib
    if _lib is not None:
        return _lib
    if dll_path is None:
        dll_path = Path(__file__).with_name("baseconv.dll")
    lib = ctypes.CDLL(str(dll_path))
    lib.base_convert_str.restype = ctypes.c_int
    lib.base_convert_str.argtypes = [
        ctypes.c_char_p,
        ctypes.c_int,
        ctypes.c_int,
        ctypes.POINTER(ctypes.c_void_p),
    ]
    lib.free_str.restype = None
    lib.free_str.argtypes = [ctypes.c_void_p]
    _lib = lib
    return lib


class BaseConvError(ValueError):
    def __init__(self, code):
        self.code = code
        super().__init__(_ERRORS.get(code, "unknown error"))


def convert(text, from_base, to_base):
    lib = load()
    out = ctypes.c_void_p()
    rc = lib.base_convert_str(
        str(text).encode("ascii"),
        int(from_base),
        int(to_base),
        ctypes.byref(out),
    )
    if rc != 0:
        raise BaseConvError(rc)
    try:
        if not out.value:
            raise BaseConvError(-4)
        return ctypes.cast(out.value, ctypes.c_char_p).value.decode("ascii")
    finally:
        lib.free_str(out.value)
