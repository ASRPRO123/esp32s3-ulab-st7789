from setuptools import setup, Extension
import sys

COMPILE_FLAGS = (
    ["/O2", "/W3"] if sys.platform == "win32" else ["-O2"]
)

ext = Extension(
    name="mpctypes",
    sources=["ctypes_pc.c"],
    include_dirs=[".", "../modules/ctypes"],
    extra_compile_args=COMPILE_FLAGS,
)

setup(
    name="mpctypes",
    version="0.1.0",
    description="CPython 3.13 win-amd64 mirror of the firmware ctypes scalar types",
    ext_modules=[ext],
)
