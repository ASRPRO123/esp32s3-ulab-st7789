#ifndef CTYPES_COMMON_H
#define CTYPES_COMMON_H

#include <stdint.h>

enum { CT_SINT = 0, CT_UINT = 1, CT_FLOAT = 2 };

typedef struct {
    uint8_t size;
    uint8_t kind;
} ct_type_t;

#define CT_TYPE_INT8   { 1, CT_SINT }
#define CT_TYPE_UINT8  { 1, CT_UINT }
#define CT_TYPE_INT16  { 2, CT_SINT }
#define CT_TYPE_UINT16 { 2, CT_UINT }
#define CT_TYPE_INT32  { 4, CT_SINT }
#define CT_TYPE_UINT32 { 4, CT_UINT }
#define CT_TYPE_INT64  { 8, CT_SINT }
#define CT_TYPE_UINT64 { 8, CT_UINT }
#define CT_TYPE_FLOAT  { 4, CT_FLOAT }
#define CT_TYPE_DOUBLE { 8, CT_FLOAT }

#endif
