/*
 * ulab_config.h - explicit ulab feature overrides for this firmware.
 *
 * Included from ulab/code/ulab.h when ULAB_CONFIG_FILE is defined (wired up
 * by the CI build step). Every flag below mirrors the upstream 6.12.1
 * default; the firmware deliberately does NOT strip submodules or
 * functions. Set a flag to 0 here only to reclaim flash for a specific
 * feature you do not use.
 */

#ifndef ULAB_CONFIG_H
#define ULAB_CONFIG_H

#define ULAB_SUPPORTS_COMPLEX              (1)
#define ULAB_HAS_SCIPY                     (1)
#define ULAB_MAX_DIMS                      (2)
#define NDARRAY_IS_ITERABLE                 (1)
#define NDARRAY_IS_SLICEABLE                (1)
#define ULAB_HAS_PRINTOPTIONS               (1)
#define NDARRAY_HAS_BINARY_OPS              (1)
#define NDARRAY_HAS_UNARY_OPS               (1)
#define ULAB_HAS_UTILS_MODULE               (1)
#define ULAB_HAS_USER_MODULE                (0)

#endif
