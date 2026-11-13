# manifest.py - Frozen Python modules + C module declarations
#
# This file is placed into the board directory at build time by CI.
# It includes the ESP32 port's default manifest (which freezes
# $(PORT_DIR)/modules and pulls in the standard micropython-lib bundles),
# then registers the three custom C modules.

include("$(PORT_DIR)/boards/manifest.py")

# ctypes C extension (copied into ports/esp32/modules/ctypes by CI)
c_module("$(PORT_DIR)/modules/ctypes")

# ulab C module (pristine copy of ulab/code, copied by CI)
c_module("$(PORT_DIR)/modules/ulab")

# st7789 C driver (russhughes/st7789_mpy, pinned commit, copied by CI)
c_module("$(PORT_DIR)/modules/st7789")
