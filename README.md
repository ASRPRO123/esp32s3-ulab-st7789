# esp32s3-ulab-st7789

MicroPython v1.29.0 firmware for **ESP32-S3-WROOM-1 N16R8** (16 MB Quad Flash,
8 MB Octal PSRAM), built by GitHub Actions, plus a CPython 3.13 Windows
extension mirror of the custom `ctypes` scalar types.

## Version anchors

| Component | Version / ref |
|---|---|
| MicroPython | `v1.29.0` |
| ESP-IDF | `v5.5.2` |
| ulab | `6.12.1` (pristine `code/` tree, features not stripped) |
| st7789 driver | `russhughes/st7789_mpy` @ `447d5fa8692ffc67acfc2d631595e4ded881f591` |
| Board | `ESP32_GENERIC_S3_N16R8` |
| PC extension | CPython 3.13, win-amd64, `.pyd` |

## Firmware components

| Module | Kind | Notes |
|---|---|---|
| `ulab` | C, upstream 6.12.1 | Full upstream feature set; overrides live in `modules/ulab-config/ulab_config.h` |
| `shutil` | Frozen pure Python | Thin shim over `os`; copied flat into `ports/esp32/modules/shutil.py` by CI |
| `threading` | Frozen pure Python | Subset over the built-in `_thread`; copied flat by CI. See limitations below |
| `zlib` | Frozen pure Python | Shim over the built-in `deflate.DeflateIO`; copied flat by CI |
| `deflate` | Built-in C | DEFLATE/zlib/gzip/raw codec; decompress + compress pinned on in `mpconfigboard.h` |
| `uctypes` | Built-in | Kept enabled explicitly in `mpconfigboard.h` |
| `ctypes` | Custom C extension | Minimal ctypes-compatible scalar wrapper; source in `modules/ctypes/` |
| `st7789` | C driver | russhughes driver; pins are passed at runtime; bundles JPEG (`tjpgd565`) and PNG (`pngle`/`miniz`) decoders |

## Repository layout

```
boards/ESP32_GENERIC_S3_N16R8/   board definition, sdkconfig, partitions.csv, manifest.py
modules/ctypes/                   firmware C extension (ctypes_mp.c, ctypes_common.h)
modules/shutil/shutil.py          frozen pure-Python shutil
modules/threading/threading.py    frozen pure-Python threading subset
modules/zlib/zlib.py              frozen pure-Python zlib shim over deflate
modules/ulab-config/ulab_config.h ulab feature override header
pc/                               CPython extension mirror (ctypes_pc.c, setup.py, baseconv.py)
.github/workflows/                two CI pipelines (firmware, PC .pyd)
```

## CI artifacts

### Firmware workflow — `.github/workflows/build-firmware.yml`

Runs on `ubuntu-24.04`, installs ESP-IDF v5.5.2, builds `mpy-cross`, copies the
board definition and modules into the MicroPython tree, then builds the board.
All `.bin` files under `build-ESP32_GENERIC_S3_N16R8/` are uploaded as the
`micropython-ESP32_GENERIC_S3_N16R8-firmware` artifact.

Flash layout (custom `partitions.csv`):

| Offset | Size | Image |
|---|---|---|
| `0x00000` | — | bootloader |
| `0x8000` | `0x6000` | nvs |
| `0x10000` | `0x680000` | factory app (`micropython.bin`) |
| `0x690000` | `0x970000` | VFS (SPIFFS) |

The application image `micropython.bin` is flashed at **`0x10000`**.
`firmware.bin` (if present) is the combined image flashed at `0x0`.

### PC workflow — `.github/workflows/build-pc-pyd.yml`

Runs on `windows-latest`, CPython 3.13 x64, builds `mpctypes` in place and
uploads `mpctypes.cp313-win_amd64.pyd`. On the PC the module is named
`mpctypes` so it does not shadow the standard library `ctypes`.

`pc/baseconv.py` is a pure-Python wrapper that loads the external
`baseconv.dll` through the standard library `ctypes`; it is not compiled by
CI and the DLL must be placed next to the module on the PC.

## Usage examples

### st7789 (2.4" 320×240, rotation 3)

Pins are wired in the Python code; replace the GPIO numbers with your board's
connections.

```python
from machine import SPI, Pin
import st7789

spi = SPI(1, baudrate=40000000, sck=Pin(12), mosi=Pin(11), miso=Pin(-1))

tft = st7789.ST7789(
    spi,
    320, 240,
    dc=Pin(10, Pin.OUT),
    reset=Pin(9, Pin.OUT),
    cs=Pin(13, Pin.OUT),
    backlight=Pin(14, Pin.OUT),
    rotation=3,
)
tft.init()
tft.fill(st7789.BLACK)
```

### ctypes scalar wrapper (firmware and PC)

```python
import ctypes                       # firmware: import ctypes
# on PC: import mpctypes as ctypes

i = ctypes.c_int32(1234)
print(i.value)                      # 1234
i.value = -5678
print(ctypes.sizeof(i))             # 4
print(hex(ctypes.addressof(i)))

f = ctypes.c_float(3.14)
print(f.value)
```

### baseconv.dll wrapper (PC only)

`baseconv.dll` is an x86-64 Windows native library; it cannot run on the
ESP32-S3. Load it from CPython through the standard `ctypes`:

```python
from baseconv import convert

print(convert("255", 10, 16))
```

The wrapper calls `free_str` on the result buffer after reading it; the
actual output string and case are to be confirmed against the DLL on Windows.

### ulab

```python
from ulab import numpy as np
a = np.array([1, 2, 3, 4])
print(a + a)
```

## Known limitations

- The firmware `ctypes` module is a minimal scalar wrapper: it provides the
  fixed-width scalar factories, `.value`, `sizeof` and `addressof`. It does not
  **not** implement `Structure`, `Array`, `POINTER` or function pointers; use
  `uctypes` for structured memory access.
- On the 32-bit Xtensa S3, 64-bit scalar values round-trip through
  `mp_obj_get_ll`/`mp_obj_new_int_from_ull`; values outside the firmware
  integer range follow MicroPython's normal integer semantics.
- The `threading` module is a pure-Python subset over `_thread`: `Thread`,
  `Lock`, `RLock`, `Event`, `Semaphore`, `BoundedSemaphore`, `Timer`, `local`,
  `current_thread`, `main_thread`, `enumerate`, `active_count`. Waiting is a
  `time.sleep_ms` poll loop, so wakeup has latency and burns CPU while blocked;
  the native `_thread` lock has no working timeout argument. Not implemented:
  `Condition`, `ThreadGroup`, `Barrier`, lock timeouts, signal handling, full
  `excepthook` semantics.
- The JPEG/PNG decoders are compiled into the `st7789` C module, but bitmap
  fonts and JPG/PNG image assets are not frozen into the firmware; upload them
  to the VFS at runtime.
- Compatibility of the st7789 driver with MicroPython 1.29 / IDF 5.5.2 and the
  final flash usage of the full ulab build are confirmed by the CI build log;
  any source-level incompatibility must be fixed in the CI patch step without
  altering the pinned upstream version.
- The `baseconv.dll` wrapper uses a reverse-derived prototype
  (`int base_convert_str(const char *, int, int, char **)`,
  `void free_str(char *)`) and provisional error-code mapping; confirm both
  against the DLL's C source before relying on edge-case behavior.
