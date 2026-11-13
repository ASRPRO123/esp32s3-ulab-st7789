/*
 * mpconfigboard.h - Board-specific config for ESP32-S3 N16R8
 *
 * Hardware: ESP32-S3-WROOM-1 N16R8
 *   - 16 MB Quad SPI Flash
 *   - 8 MB  Octal SPI PSRAM (OPI)
 *
 * Firmware components:
 *   - ulab 6.12.1 (upstream default feature set, not stripped)
 *   - shutil        (frozen pure-Python shim over os)
 *   - uctypes       (built-in, kept enabled explicitly)
 *   - ctypes        (custom C extension, minimal ctypes-compatible API)
 *   - st7789        (russhughes/st7789_mpy C driver)
 */

#define MICROPY_HW_BOARD_NAME       "ESP32-S3 N16R8 (16MB Flash, 8MB Octal PSRAM)"
#define MICROPY_HW_MCU_NAME         "ESP32S3"

/* Default hostname when WiFi is configured */
#define MICROPY_PY_NETWORK_HOSTNAME_DEFAULT  "mp-s3"

/* UART REPL (via on-board USB-UART bridge) */
#define MICROPY_HW_ENABLE_UART_REPL   (1)
#define MICROPY_HW_UART_REPL_BAUD     115200

/* uctypes: built-in structured-memory access, on at EXTRA_FEATURES level;
 * pinned explicitly so it stays enabled even if the ROM level changes. */
#define MICROPY_PY_UCTYPES            (1)
#define MICROPY_PY_UCTYPES_NATIVE_C_TYPES (1)

/* deflate: zlib/gzip/raw DEFLATE codec backing the frozen zlib.py shim.
 * decompress is on at EXTRA_FEATURES; compress is pinned on explicitly. */
#define MICROPY_PY_DEFLATE            (1)
#define MICROPY_PY_DEFLATE_COMPRESS   (1)

/* Flash size 16 MB, PSRAM 8 MB octal - configured via sdkconfig. */
